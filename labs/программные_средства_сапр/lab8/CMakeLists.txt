cmake_minimum_required(VERSION 3.21)
project(lab8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT WIN32 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Bundled glut32.dll requires a 32-bit Windows toolchain. Use --preset mingw32-glut.")
endif()

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(OpenGL REQUIRED)
set(GLUT_BIN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/glut-3.7.6-bin")
# MinGW ld теряет кириллицу в абсолютном пути. Внутри сборки Ninja передаст относительный путь.
configure_file("${GLUT_BIN_DIR}/glut32.lib" glut32.lib COPYONLY)
add_library(GLUT::GLUT SHARED IMPORTED GLOBAL)
set_target_properties(GLUT::GLUT PROPERTIES
    IMPORTED_LOCATION "${GLUT_BIN_DIR}/glut32.dll"
    IMPORTED_IMPLIB "${CMAKE_CURRENT_BINARY_DIR}/glut32.lib"
    INTERFACE_INCLUDE_DIRECTORIES "${GLUT_BIN_DIR}"
    INTERFACE_COMPILE_DEFINITIONS "GLUT_NO_LIB_PRAGMA;NOMINMAX"
    INTERFACE_LINK_LIBRARIES "OpenGL::GL")

add_subdirectory(shared)
add_subdirectory(instance/solution-wave)
