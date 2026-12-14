cmake_minimum_required(VERSION 3.19)
project(TestLog4Qt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to Debug for single-config generators (Ninja, Makefiles) when no
# build type is given, so the output never lands in an unnamed folder.
get_property(_is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT _is_multi_config AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Put binaries in <build>/Debug, <build>/Release, ...
# The generator expression stops multi-config generators (Visual Studio)
# from appending another per-config subfolder.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

# NOTE: the prebuilt Log4Qt binaries in Log4Qt/lib were built against Qt 5.
# Rebuild Log4Qt against Qt 6 and replace them before linking.
list(APPEND EXTRA_LIBS debug ${PROJECT_SOURCE_DIR}/Log4Qt/lib/log4qt_d.lib)
list(APPEND EXTRA_LIBS optimized ${PROJECT_SOURCE_DIR}/Log4Qt/lib/log4qt.lib)
list(APPEND EXTRA_INCLUDES "${PROJECT_SOURCE_DIR}/Log4Qt/include")

qt_add_executable(${PROJECT_NAME}
  WIN32 MACOSX_BUNDLE
  main.cpp
  Widget.cpp
  Widget.h
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt::Widgets ${EXTRA_LIBS})

target_include_directories(${PROJECT_NAME} PRIVATE ${EXTRA_INCLUDES})

install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ${PROJECT_NAME}
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
