# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/segment_and_point_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/segment_and_point_autogen.dir/ParseCache.txt"
  "segment_and_point_autogen"
  )
endif()
