# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\CheckersGameProject_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\CheckersGameProject_autogen.dir\\ParseCache.txt"
  "CheckersGameProject_autogen"
  )
endif()
