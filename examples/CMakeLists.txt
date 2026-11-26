cmake_minimum_required(VERSION 3.10)

#Configuration du projet

project(SDL2_GuiTK_Examples)

set(LIBRARY_OUTPUT_PATH bin/${CMAKE_BUILD_TYPE})

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")

# INCLUDE(FindOpenGL)
# find_package(OpenGL REQUIRED)

# INCLUDE(FindPkgConfig)


# PKG_SEARCH_MODULE(SDL2 REQUIRED sdl2)
# PKG_SEARCH_MODULE(SDL2IMAGE REQUIRED SDL2_image>=2.0.0)
# PKG_SEARCH_MODULE(SDL2TTF REQUIRED SDL2_ttf>=2.0.0)
# if(SDL2IMAGE_FOUND)
#   add_definitions(-DHAVE_SDL_SDL_IMAGE_H)
# endif()

#INCLUDE_DIRECTORIES(${SDL2_INCLUDE_DIRS} ${SDL2IMAGE_INCLUDE_DIRS})
#TARGET_LINK_LIBRARIES(${PROJECT_NAME} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES})

#Inclusion des en-têtes publics

include_directories(
  include
  # ${OPENGL_INCLUDE_DIR}
  # ${SDL2_INCLUDE_DIRS}
  # ${SDL2IMAGE_INCLUDE_DIRS}
  # ${SDL2TTF_INCLUDE_DIRS}
  # ../git/include
)

#link_directories()


#Configuration de la bibliothèque


add_executable(
  testbutton
  src/testbutton.c
)
target_link_libraries(
  testbutton
  SDL2GUITK::SDL2GUITKSTATIC
  ${OPENGL_opengl_LIBRARY}
  #SDL2_guitk
  #${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testalign
  src/testalign.c
)
target_link_libraries(
  testalign
  SDL2GUITK::SDL2GUITK
  #${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testbox
  src/testbox.c
)
target_link_libraries(
  testbox
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  #${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testbox1
  src/testbox1.c
)
target_link_libraries(
  testbox1
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  # ${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testentry
  src/testentry.c
)
target_link_libraries(
  testentry
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  # ${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testimage
  src/testimage.c
)
target_link_libraries(
  testimage
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  # ${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testmenu
  src/testmenu.c
)
target_link_libraries(
  testmenu
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  # ${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testwin
  src/testwin.c
)
target_link_libraries(
  testwin
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  # ${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testall
  src/testall.c
)
target_link_libraries(
  testall
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  # ${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testviewport
  src/testviewport.c
)
target_link_libraries(
  testviewport
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  # ${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testscrolledwindow
  src/testscrolledwindow.c
)
target_link_libraries(
  testscrolledwindow
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  # ${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)

add_executable(
  testbuilder
  src/testbuilder.c
)
target_link_libraries(
  testbuilder
  SDL2GUITK::SDL2GUITK
  # SDL2_guitk
  # ${OPENGL_gl_LIBRARY} ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${SDL2TTF_LIBRARIES}
)


#file(
#
#        GLOB_RECURSE
#
#        headers_files
#
#        include/*
#
#)

#add the install targets
#install (TARGETS sdl2_guitk DESTINATION lib)
#install (DIRECTORY      include/SDL
#         DESTINATION include)
