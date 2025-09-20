# GameFramework CMake configuration file


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was GameFrameworkConfig.cmake.in                            ########

get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

macro(set_and_check _var _file)
  set(${_var} "${_file}")
  if(NOT EXISTS "${_file}")
    message(FATAL_ERROR "File or directory ${_file} referenced by variable ${_var} does not exist !")
  endif()
endmacro()

macro(check_required_components _NAME)
  foreach(comp ${${_NAME}_FIND_COMPONENTS})
    if(NOT ${_NAME}_${comp}_FOUND)
      if(${_NAME}_FIND_REQUIRED_${comp})
        set(${_NAME}_FOUND FALSE)
      endif()
    endif()
  endforeach()
endmacro()

####################################################################################

# Find required dependencies
find_dependency(SDL2 REQUIRED)
find_dependency(wxWidgets REQUIRED COMPONENTS core base html)

# Include framework targets
include("${CMAKE_CURRENT_LIST_DIR}/GameFrameworkTargets.cmake")

# Verify framework targets exist
check_required_components(GameFramework)

# Set framework variables for compatibility
set(GAMEFRAMEWORK_FOUND TRUE)
set(GAMEFRAMEWORK_VERSION "1.0.0")
set(GAMEFRAMEWORK_INCLUDE_DIRS "/usr/local/include/framework")
set(GAMEFRAMEWORK_LIBRARIES GameFramework::Framework)

# Legacy variables
set(GameFramework_FOUND ${GAMEFRAMEWORK_FOUND})
set(GameFramework_VERSION ${GAMEFRAMEWORK_VERSION})
set(GameFramework_INCLUDE_DIRS ${GAMEFRAMEWORK_INCLUDE_DIRS})
set(GameFramework_LIBRARIES ${GAMEFRAMEWORK_LIBRARIES})

message(STATUS "Found GameFramework: ${GAMEFRAMEWORK_VERSION}")
