# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_navigationClient_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED navigationClient_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(navigationClient_FOUND FALSE)
  elseif(NOT navigationClient_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(navigationClient_FOUND FALSE)
  endif()
  return()
endif()
set(_navigationClient_CONFIG_INCLUDED TRUE)

# output package information
if(NOT navigationClient_FIND_QUIETLY)
  message(STATUS "Found navigationClient: 0.0.0 (${navigationClient_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'navigationClient' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${navigationClient_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(navigationClient_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${navigationClient_DIR}/${_extra}")
endforeach()
