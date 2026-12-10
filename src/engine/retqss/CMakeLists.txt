# retQSS: geometry and particle tracking library on top of the QSS engine.
# Uses the system CGAL (header-only since 5.0), plus GMP and MPFR.

if(QSS_ENABLE_RETQSS STREQUAL "ON")
  set(_retqss_find_mode REQUIRED)
else()
  set(_retqss_find_mode QUIET)
endif()

set(CGAL_DO_NOT_WARN_ABOUT_CMAKE_BUILD_TYPE TRUE)
find_package(CGAL 5.0 ${_retqss_find_mode})
find_library(GMP_LIBRARY gmp)
find_library(MPFR_LIBRARY mpfr)

if(NOT CGAL_FOUND OR NOT GMP_LIBRARY OR NOT MPFR_LIBRARY)
  if(QSS_ENABLE_RETQSS STREQUAL "ON")
    message(FATAL_ERROR "retQSS requested but CGAL/GMP/MPFR not found (install libcgal-dev libgmp-dev libmpfr-dev).")
  endif()
  message(WARNING "retQSS disabled: CGAL/GMP/MPFR not found (install libcgal-dev libgmp-dev libmpfr-dev).")
  set(QSS_RETQSS_BUILT OFF PARENT_SCOPE)
  return()
endif()

message(STATUS "retQSS enabled (CGAL ${CGAL_VERSION}).")
set(QSS_RETQSS_BUILT ON PARENT_SCOPE)

add_library(retqss STATIC)
set_target_properties(retqss PROPERTIES DEBUG_POSTFIX "d" POSITION_INDEPENDENT_CODE ON)

target_sources(
    retqss
    PRIVATE
        retqss_aabb_tree.cc
        retqss_debug.cc
        retqss_exceptions.cc
        retqss_face_crossing_algorithm.cc
        retqss_face_neighborhood.cc
        retqss_geometry.cc
        retqss_interface.cc
        retqss_intersection_locator.cc
        retqss_logical_face.cc
        retqss_model_api.cc
        retqss_open_volume.cc
        retqss_parser.cc
        retqss_particle.cc
        retqss_particle_neighbor.cc
        retqss_particle_neighborhood.cc
        retqss_particle_tracker.cc
        retqss_polyhedral_volume.cc
        retqss_polyhedron.cc
        retqss_polyhedron_face.cc
        retqss_qss_solver_interface.cc
        retqss_simulator_interface.cc
        retqss_stats.cc
        retqss_trajectory.cc
        retqss_utilities.cc
        retqss_volume.cc
        retqss_volume_neighbor.cc
        retqss_volume_neighborhood.cc
        retqss_volume_neighborhood_impl.cc
)

target_include_directories(retqss PUBLIC ${ENGINE_DIR} ${CMAKE_CURRENT_SOURCE_DIR})
# Header-only use of CGAL: take its include dirs/definitions, but don't propagate
# a link dependency on the imported target into the static archive.
target_include_directories(retqss SYSTEM PRIVATE $<TARGET_PROPERTY:CGAL::CGAL,INTERFACE_INCLUDE_DIRECTORIES>)
target_compile_definitions(retqss PRIVATE $<TARGET_PROPERTY:CGAL::CGAL,INTERFACE_COMPILE_DEFINITIONS>)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_compile_options(retqss PRIVATE -g -Wall)
else()
  target_compile_options(retqss PRIVATE -O2 -Wall)
  target_compile_definitions(retqss PRIVATE NDEBUG)
endif()

option(QSS_RETQSS_DEBUG "Enable retQSS debug traces" OFF)
if(QSS_RETQSS_DEBUG)
  target_compile_definitions(retqss PRIVATE RETQSS_DEBUG)
endif()

install(
    TARGETS retqss
    ARCHIVE DESTINATION lib
    COMPONENT retqss-libraries
)
