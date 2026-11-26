cmake_minimum_required(VERSION 3.10)

project(sdl_guitk
    LANGUAGES C
    VERSION 0.0.1
    HOMEPAGE_URL "https://sojotz.abadcafe.org"
    DESCRIPTION "C/C++ GUI toolkit designed for SDL environnements (GTK-style).")

if(NOT SDLGUITK_BUILD_SHARED)
    option(SDLGUITK_BUILD_SHARED "Enable building SDL_GuiTK shared library" ON)
endif(NOT SDLGUITK_BUILD_SHARED)
if(NOT SDLGUITK_BUILD_STATIC)
    option(SDLGUITK_BUILD_STATIC "Enable building SDL_GuiTK static library" ON)
endif(NOT SDLGUITK_BUILD_STATIC)
if(NOT SDLGUITK_BUILD_EXAMPLES)
    option(SDLGUITK_BUILD_EXAMPLES "Enable building SDL_GuiTK server program" ON)
endif(NOT SDLGUITK_BUILD_EXAMPLES)

if(CMAKE_BUILD_TYPE STREQUAL "")
    # CMake defaults to leaving CMAKE_BUILD_TYPE empty. This screws up
    # differentiation between debug and release builds.
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose the type of build, options are: None (CMAKE_CXX_FLAGS or CMAKE_C_FLAGS used) Debug Release." FORCE)
endif()

if(ANDROID)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DANDROID")
endif(ANDROID)
if(LINUX)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DLINUX")
endif(LINUX)
if(WIN32)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DWIN32 -Dflecs_EXPORTS")
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
    set(WIN32_LIBRARIES "wsock32 -lWs2_32")
else()
    set(WIN32_LIBRARIES "")
endif(WIN32)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY lib/${CMAKE_BUILD_TYPE})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY bin/${CMAKE_BUILD_TYPE})

# set(CMAKE_CXX_STANDARD 20)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -DDEBUG_LEVEL=2")
set(DEBUG_LEVEL "2")

find_package(Gettext)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DHAVE_STRING_H -DSTDC_HEADERS -DENABLE_NLS")
# gettext_process_pot_files()

# SOJOTZ_PROTOTYPE_SDL remains the default for all
if(ANDROID OR APPLE OR WIN32)
    if(ANDROID)
        # set(SOJOTZ_PROTOTYPE_SDL "False" CACHE BOOL "Compile with SDL Prototype")
        # set(SOJOTZ_PROTOTYPE_SELECT "True" CACHE BOOL "Use select() for file descriptor")
    endif(ANDROID)
    if(APPLE)
        # set(SOJOTZ_PROTOTYPE_SDL "False" CACHE BOOL "Compile with SDL Prototype")
        # set(SOJOTZ_PROTOTYPE_SELECT "False" CACHE BOOL "Use select() for file descriptor")
    endif(APPLE)
    if(WIN32)
        # set(SOJOTZ_PROTOTYPE_SDL "False" CACHE BOOL "Compile with SDL Prototype")
        # set(SOJOTZ_PROTOTYPE_SELECT "True" CACHE BOOL "Use select() for file descriptor")
    endif(WIN32)
else()
    # set(SOJOTZ_PROTOTYPE_SDL "False" CACHE BOOL "Compile with SDL Prototype")
    # set(SOJOTZ_PROTOTYPE_SELECT "False" CACHE BOOL "Use select() for file descriptor")
endif(ANDROID OR APPLE OR WIN32)

set(OpenGL_GL_PREFERENCE "GLVND")
INCLUDE(FindOpenGL)
find_package(OpenGL REQUIRED)

include(FindPkgConfig)
pkg_search_module(SDL2 REQUIRED sdl2)
pkg_search_module(SDL2NET REQUIRED SDL2_net>=2.0.0)
pkg_search_module(SDL2IMAGE REQUIRED SDL2_image>=2.0.0)
pkg_search_module(SDL2TTF REQUIRED SDL2_ttf>=2.0.0)

include(FetchContent)
set(BUILD_SHARED_LIBS "OFF")
fetchcontent_declare(
    libXML2
    GIT_REPOSITORY https://gitlab.gnome.org/GNOME/libxml2.git
    GIT_TAG v2.15.4
)
fetchcontent_makeavailable(libXML2)

#set(SOJOTZ_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}" STRING "SoJoTz headers path")
#message ("XML2 src: ${libxml2_SOURCE_DIR}")
#message ("XML2 lib: ${libxml2_LIBRARIES}")

include_directories(
    ./include
    ${SDL2_INCLUDE_DIRS}
    ${libxml2_SOURCE_DIR}
)

file(
    GLOB_RECURSE
    lib_files
    src/*
    include/*
)

if(SDLGUITK_BUILD_STATIC)
    add_library(
        SDL2_guitkstatic
        STATIC
        ${lib_files}
    )
    add_library(SDL2GUITK::SDL2GUITKSTATIC ALIAS SDL2_guitkstatic)

    target_link_libraries(
        SDL2_guitkstatic
        ${SDL2_LIBRARIES}
        ${SDL2NET_LIBRARIES}
        ${SDL2IMAGE_LIBRARIES}
        ${SDL2TTF_LIBRARIES}
        ${WIN32_LIBRARIES}
        ${OPENGL_gl_LIBRARY}
        LibXml2
    )
endif(SDLGUITK_BUILD_STATIC)

if(SDLGUITK_BUILD_SHARED)
    add_library(
        SDL2_guitk
        SHARED
        ${lib_files}
    )
    add_library(SDL2GUITK::SDL2GUITK ALIAS SDL2_guitk)

    target_link_libraries(
        SDL2_guitk
        ${SDL2_LIBRARIES}
        ${SDL2NET_LIBRARIES}
        ${SDL2IMAGE_LIBRARIES}
        ${SDL2TTF_LIBRARIES}
        ${WIN32_LIBRARIES}
        ${OPENGL_opengl_LIBRARY}
        LibXml2
    )

    install(
        TARGETS SDL2_guitk
        DESTINATION lib
    )
endif(SDLGUITK_BUILD_SHARED)

if(SDLGUITK_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif(SDLGUITK_BUILD_EXAMPLES)

if(NOT ANDROID)
    # uninstall
    add_custom_target(uninstall "${CMAKE_COMMAND}" -P "${CMAKE_CURRENT_SOURCE_DIR}/uninstall.cmake")
endif(NOT ANDROID)
