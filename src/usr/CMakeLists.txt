cmake_minimum_required(VERSION 3.16)

project(MMOC-User-Libs)

# Pin the C dialect to gnu17 (see engine/CMakeLists.txt).
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)



# # Output directories
# set(BUILD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build)
# set(LIB_DIR ${BUILD_DIR}/lib)

# # Create output directories
# file(MAKE_DIRECTORY
#       ${BUILD_DIR}
#       ${LIB_DIR}      
# )

# Libraries
add_library(mmo-math STATIC)
add_library(mmo-file STATIC)

target_include_directories(mmo-math PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include ${QSS_SOLVER_ROOT})
target_include_directories(mmo-file PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include ${QSS_SOLVER_ROOT})

# Source files.
add_subdirectory(src)

# retQSS domain helper libraries (PIC, molecular dynamics, boids, covid19,
# individual infection). They use retQSS internals, hence the system CGAL.
set(QSS_ENABLE_RETQSS AUTO CACHE STRING "Build the retQSS helper libraries (AUTO, ON, OFF)")
set_property(CACHE QSS_ENABLE_RETQSS PROPERTY STRINGS AUTO ON OFF)
set(RETQSS_HELPER_LIBS "")
if(NOT QSS_ENABLE_RETQSS STREQUAL "OFF")
  set(CMAKE_CXX_STANDARD 17)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  set(CGAL_DO_NOT_WARN_ABOUT_CMAKE_BUILD_TYPE TRUE)
  if(QSS_ENABLE_RETQSS STREQUAL "ON")
    find_package(CGAL 5.0 REQUIRED)
  else()
    find_package(CGAL 5.0 QUIET)
  endif()
  if(CGAL_FOUND)
    foreach(helper pic md boids covid19 indinf)
      add_library(retqss-${helper} STATIC ${CMAKE_CURRENT_SOURCE_DIR}/src/retqss_${helper}.cc)
      target_include_directories(retqss-${helper} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include ${QSS_SOLVER_ROOT}/engine)
      target_include_directories(retqss-${helper} SYSTEM PRIVATE $<TARGET_PROPERTY:CGAL::CGAL,INTERFACE_INCLUDE_DIRECTORIES>)
      target_compile_definitions(retqss-${helper} PRIVATE $<TARGET_PROPERTY:CGAL::CGAL,INTERFACE_COMPILE_DEFINITIONS>)
      set_target_properties(retqss-${helper} PROPERTIES POSITION_INDEPENDENT_CODE ON)
      list(APPEND RETQSS_HELPER_LIBS retqss-${helper})
    endforeach()
    message(STATUS "retQSS helper libraries enabled (CGAL ${CGAL_VERSION}).")
  else()
    message(WARNING "retQSS helper libraries disabled: CGAL not found (install libcgal-dev).")
  endif()
endif()

# install
install(
    TARGETS mmo-file mmo-math ${RETQSS_HELPER_LIBS}
    RUNTIME DESTINATION lib
    COMPONENT mmo-libraries
    LIBRARY
        DESTINATION lib
        PERMISSIONS
            OWNER_READ
            OWNER_WRITE
            OWNER_EXECUTE
            GROUP_READ
            GROUP_EXECUTE
            WORLD_READ
            WORLD_EXECUTE
    COMPONENT mmo-libraries
)
