#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "SkePU::skepu-tool" for configuration "Release"
set_property(TARGET SkePU::skepu-tool APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(SkePU::skepu-tool PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/bin/skepu-tool"
  )

list(APPEND _cmake_import_check_targets SkePU::skepu-tool )
list(APPEND _cmake_import_check_files_for_SkePU::skepu-tool "${_IMPORT_PREFIX}/bin/skepu-tool" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
