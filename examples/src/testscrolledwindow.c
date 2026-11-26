#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL_guitk.h>
#include <SDL2/SDL_guitk_main.h>


static SDLGuiTK_Widget *win_widget;
static SDLGuiTK_Widget *box1;
static SDLGuiTK_Widget *scrolledwindow1;
static SDLGuiTK_Widget *viewport1;
static SDLGuiTK_Widget *image1;
static SDLGuiTK_Widget *button1;


static void * TestEnter( SDLGuiTK_Widget *widget, void *data )
{
  SDLGuiTK_widget_show( box1 );
  printf( "TestEnter called on elements %d: show \n", (int) data );
  return (void *) NULL;
}

static void * TestLeave( SDLGuiTK_Widget *widget, void *data )
{
  SDLGuiTK_widget_hide( box1 );
  printf( "TestLeave called on elements %d: hide \n", (int) data );
  return (void *) NULL;
}

static void * TestQuit( SDLGuiTK_Widget *widget, void *data )
{
  SDLGuiTK_main_quit();
/*   SDLGuiTK_widget_hide( box1 ); */
  printf( "TestQuit called on elements %d: hide \n", (int) data );
  return (void *) NULL;
}


int main(int argc, char *argv[])
{

  SDLGuiTK_init( argc, argv );

  win_widget = SDLGuiTK_window_new();
  SDLGuiTK_window_set_title( win_widget, "! TEST Entry !" );
  SDLGuiTK_widget_set_size_request( win_widget, 50, 50 );
  SDLGuiTK_widget_show( win_widget );
SDLGuiTK_container_set_border_width( SDLGuiTK_CONTAINER(win_widget), 3);
  /* box1 = SDLGuiTK_vbox_new(); */
  /* SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_widget), box1 ); */
  /* SDLGuiTK_widget_show( box1 ); */
/*   SDLGuiTK_box_set_homogeneous( SDLGuiTK_BOX(box1), SDL_TRUE ); */
/*   SDLGuiTK_box_set_spacing( SDLGuiTK_BOX(box1), 5 ); */
/*   SDLGuiTK_container_set_border_width( SDLGuiTK_CONTAINER(box1), 10 ); */


    scrolledwindow1 = SDLGuiTK_scrolled_window_new();
//    SDLGuiTK_box_pack_start( SDLGuiTK_BOX(box1), scrolledwindow1, \
//			   SDL_FALSE, SDL_FALSE, 0 );
    SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_widget), scrolledwindow1 );
    SDLGuiTK_widget_show( scrolledwindow1 );

/*
 * viewport1 = SDLGuiTK_viewport_new(NULL, NULL);
  SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_widget), viewport1 );
    SDLGuiTK_widget_show( viewport1 );
*/

  image1 = SDLGuiTK_image_new_from_file( "test.bmp" );
    SDLGuiTK_container_add( SDLGuiTK_CONTAINER(scrolledwindow1), image1 );
  SDLGuiTK_widget_show( image1 );

    SDLGuiTK_Widget * win2_widget = SDLGuiTK_window_new();
    SDLGuiTK_window_set_title( win2_widget, "! TEST Entry !" );
    SDLGuiTK_widget_set_size_request( win2_widget, 50, 50 );
    SDLGuiTK_widget_show( win2_widget );
    SDLGuiTK_container_set_border_width( SDLGuiTK_CONTAINER(win2_widget), 3);
    
    SDLGuiTK_Widget * scrolledwindow2 = SDLGuiTK_scrolled_window_new();
    SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win2_widget), scrolledwindow2 );
    SDLGuiTK_widget_show( scrolledwindow2 );

    SDLGuiTK_Widget * box2 = SDLGuiTK_vbox_new();
    SDLGuiTK_container_add( SDLGuiTK_CONTAINER(scrolledwindow2), box2 );
    SDLGuiTK_widget_show( box2 );

    SDLGuiTK_Widget * button2a = SDLGuiTK_button_new_with_label( "Quit" );
    SDLGuiTK_box_pack_start(SDLGuiTK_BOX(box2), button2a, \
                            SDL_FALSE, SDL_FALSE, 0 );
    SDLGuiTK_widget_show( button2a );
    SDLGuiTK_Widget * button2b = SDLGuiTK_button_new_with_label( "Quit" );
    SDLGuiTK_box_pack_start( SDLGuiTK_BOX(box2), button2b, \
        SDL_FALSE, SDL_FALSE, 0 );
    SDLGuiTK_widget_show( button2b );
    SDLGuiTK_Widget * button2c = SDLGuiTK_button_new_with_label( "Quit" );
    SDLGuiTK_box_pack_start( SDLGuiTK_BOX(box2), button2c, \
        SDL_FALSE, SDL_FALSE, 0 );
    SDLGuiTK_widget_show( button2c );
    
    
  /* button1 = SDLGuiTK_button_new_with_label( "Quit" ); */
  /* SDLGuiTK_box_pack_start( SDLGuiTK_BOX(box1), button1, \ */
		/* 	   SDL_FALSE, SDL_FALSE, 0 ); */
  /* SDLGuiTK_widget_show( button1 ); */

  /* SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(button1), \ */
		/* 	   "released", \ */
		/* 	   TestQuit, (void *) 2 ); */

/*   SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(label2), \ */
/* 			   "leave", \ */
/* 			   TestLeave, (void *) 2 ); */

  SDLGuiTK_main();

  exit(0);
}
