
#define CL_TARGET_OPENCL_VERSION 120

#include <CL/cl.h>

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

// Read the OpenCL kernel source from a file
char *read_file(const char *filename)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Could not open %s\n", filename);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    if (size < 0) {
        fclose(file);
        return NULL;
    }

    char *source = malloc((size_t)size + 1);

    if (source == NULL) {
        fclose(file);
        return NULL;
    }

    size_t read_size = fread(source, 1, (size_t)size, file);
    source[read_size] = '\0';

    fclose(file);
    return source;
}

int main(int argc, char **argv)
{
    // --------------------------------
    // 1. Read array size from terminal
    // --------------------------------

    if (argc != 2) {
        printf("Usage: %s <array_size>\n", argv[0]);
        return 1;
    }

    errno = 0;
    char *end;
    unsigned long parsed = strtoul(argv[1], &end, 10);

    if (errno != 0 || *end != '\0' ||
        parsed == 0 || parsed > UINT_MAX) {
        printf("Invalid array size\n");
        return 1;
    }

    unsigned int length = (unsigned int)parsed;
    size_t bytes = (size_t)length * sizeof(int);

    // --------------------------------
    // 2. Allocate memory in CPU
    // --------------------------------

    int *data = malloc(bytes);

    if (data == NULL) {
        printf("CPU memory allocation failed\n");
        return 1;
    }

    for (unsigned int i = 0; i < length; i++) {
        data[i] = i;
    }

    printf("Original: ");

    for (unsigned int i = 0; i < length; i++) {
        printf("%d ", data[i]);
    }

    printf("\n");

    // --------------------------------
    // 3. Initialize OpenCL
    // --------------------------------

    cl_int err;

    cl_platform_id platform;
    cl_device_id device;

    cl_context context = NULL;
    cl_command_queue queue = NULL;
    cl_program program = NULL;
    cl_kernel kernel = NULL;
    cl_mem buffer = NULL;

    char *source = NULL;

    // Find an OpenCL platform
    err = clGetPlatformIDs(1, &platform, NULL);

    if (err != CL_SUCCESS) {
        printf("No OpenCL platform found: %d\n", err);
        goto cleanup;
    }

    // Try to find a GPU
    err = clGetDeviceIDs(
        platform,
        CL_DEVICE_TYPE_GPU,
        1,
        &device,
        NULL
    );

    if (err != CL_SUCCESS) {
        printf("No GPU found on this platform. Trying CPU...\n");

        err = clGetDeviceIDs(
            platform,
            CL_DEVICE_TYPE_CPU,
            1,
            &device,
            NULL
        );

        if (err != CL_SUCCESS) {
            printf("No OpenCL device found\n");
            goto cleanup;
        }
    }

    // Create context
    context = clCreateContext(
        NULL,
        1,
        &device,
        NULL,
        NULL,
        &err
    );

    if (err != CL_SUCCESS) {
        printf("Context creation failed: %d\n", err);
        goto cleanup;
    }

    // Create command queue
    queue = clCreateCommandQueue(
        context,
        device,
        0,
        &err
    );

    if (err != CL_SUCCESS) {
        printf("Queue creation failed: %d\n", err);
        goto cleanup;
    }

    // --------------------------------
    // 4. Load and compile kernel
    // --------------------------------

    source = read_file("kernel.cl");

    if (source == NULL) {
        goto cleanup;
    }

    program = clCreateProgramWithSource(
        context,
        1,
        (const char **)&source,
        NULL,
        &err
    );

    if (err != CL_SUCCESS) {
        printf("Program creation failed: %d\n", err);
        goto cleanup;
    }

    err = clBuildProgram(
        program,
        1,
        &device,
        NULL,
        NULL,
        NULL
    );

    if (err != CL_SUCCESS) {
        printf("Kernel compilation failed: %d\n", err);

        // Show compiler error log
        size_t log_size = 0;

        clGetProgramBuildInfo(
            program,
            device,
            CL_PROGRAM_BUILD_LOG,
            0,
            NULL,
            &log_size
        );

        char *log = malloc(log_size + 1);

        if (log != NULL) {
            clGetProgramBuildInfo(
                program,
                device,
                CL_PROGRAM_BUILD_LOG,
                log_size,
                log,
                NULL
            );

            log[log_size] = '\0';
            printf("%s\n", log);
            free(log);
        }

        goto cleanup;
    }

    // Create kernel object
    kernel = clCreateKernel(
        program,
        "add_index",
        &err
    );

    if (err != CL_SUCCESS) {
        printf("Kernel creation failed: %d\n", err);
        goto cleanup;
    }

    // --------------------------------
    // 5. Allocate memory in GPU
    // --------------------------------

    buffer = clCreateBuffer(
        context,
        CL_MEM_READ_WRITE,
        bytes,
        NULL,
        &err
    );

    if (err != CL_SUCCESS) {
        printf("GPU buffer creation failed: %d\n", err);
        goto cleanup;
    }

    // --------------------------------
    // 6. Copy data from CPU to GPU
    // --------------------------------

    err = clEnqueueWriteBuffer(
        queue,
        buffer,
        CL_TRUE,
        0,
        bytes,
        data,
        0,
        NULL,
        NULL
    );

    if (err != CL_SUCCESS) {
        printf("Write buffer failed: %d\n", err);
        goto cleanup;
    }

    // --------------------------------
    // 7. Set kernel arguments
    // --------------------------------

    err = clSetKernelArg(
        kernel,
        0,
        sizeof(cl_mem),
        &buffer
    );

    if (err != CL_SUCCESS) {
        printf("Setting buffer argument failed: %d\n", err);
        goto cleanup;
    }

    err = clSetKernelArg(
        kernel,
        1,
        sizeof(length),
        &length
    );

    if (err != CL_SUCCESS) {
        printf("Setting length argument failed: %d\n", err);
        goto cleanup;
    }

    // --------------------------------
    // 8. Execute kernel
    // --------------------------------

    size_t global_work_size = length;

    err = clEnqueueNDRangeKernel(
        queue,
        kernel,
        1,
        NULL,
        &global_work_size,
        NULL,
        0,
        NULL,
        NULL
    );

    if (err != CL_SUCCESS) {
        printf("Kernel execution failed: %d\n", err);
        goto cleanup;
    }

    // --------------------------------
    // 9. Copy results from GPU to CPU
    // --------------------------------

    err = clEnqueueReadBuffer(
        queue,
        buffer,
        CL_TRUE,
        0,
        bytes,
        data,
        0,
        NULL,
        NULL
    );

    if (err != CL_SUCCESS) {
        printf("Read buffer failed: %d\n", err);
        goto cleanup;
    }

    printf("Result:   ");

    for (unsigned int i = 0; i < length; i++) {
        printf("%d ", data[i]);
    }

    printf("\n");

cleanup:

    // --------------------------------
    // 10. Release resources
    // --------------------------------

    if (buffer) clReleaseMemObject(buffer);
    if (kernel) clReleaseKernel(kernel);
    if (program) clReleaseProgram(program);
    if (queue) clReleaseCommandQueue(queue);
    if (context) clReleaseContext(context);

    free(source);
    free(data);

    return err == CL_SUCCESS ? 0 : 1;
}
