# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\EinsteinChess_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\EinsteinChess_autogen.dir\\ParseCache.txt"
  "EinsteinChess_autogen"
  )
endif()
