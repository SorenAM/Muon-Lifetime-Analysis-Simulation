#----------------------------------------------------------------------------
# Setup the project
#
cmake_minimum_required(VERSION 3.16)
project(muLifetime)

#----------------------------------------------------------------------------
# Find Geant4 package, activating all available UI and Vis drivers by default
# See the documentation for a guide on how to enable/disable specific components
#
find_package(Geant4 REQUIRED ui_all vis_all)

#----------------------------------------------------------------------------
# Locate sources and headers for this project
# NB: headers are included so they will show up in IDEs
#
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)

#----------------------------------------------------------------------------
# Add the executable, use our local headers, and link it to the Geant4 libraries
#
add_executable(muLifetime muLifetime.cc ${sources} ${headers})
target_include_directories(muLifetime PRIVATE include)
target_link_libraries(muLifetime PRIVATE ${Geant4_LIBRARIES})

#----------------------------------------------------------------------------
# Copy macros into the build directory so running from build/ works
#
set(MULIFETIME_SCRIPTS
  macros/run.mac
  macros/vis.mac
)

foreach(_script ${MULIFETIME_SCRIPTS})
  get_filename_component(_name ${_script} NAME)
  configure_file(
    ${PROJECT_SOURCE_DIR}/${_script}
    ${PROJECT_BINARY_DIR}/${_name}
    COPYONLY
  )
endforeach()
