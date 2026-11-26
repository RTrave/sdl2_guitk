#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL_guitk.h>
#include <SDL2/SDL_guitk_main.h>




/* static void * TestEnter( SDLGuiTK_Widget *widget, void *data ) */
/* { */
/*   SDLGuiTK_widget_show( label1 ); */

/*   printf( "TestEnter called on elements %d: show label\n", (int) data ); */
/*   return (void *) NULL; */
/* } */

/* static void * TestLeave( SDLGuiTK_Widget *widget, void *data ) */
/* { */
/*   SDLGuiTK_widget_hide( label1 ); */

/*   printf( "TestLeave called on elements %d: hide label\n", (int) data ); */
/*   return (void *) NULL; */
/* } */

static int test=0;

static void * Quit( SDLGuiTK_Widget *widget, void *data, void *event )
{
  SDLGuiTK_main_quit();
  printf( "Quit called on elements %d: hide \n", (int) data );
  return (void *) NULL;
}


static SDLGuiTK_Widget *win_label;
static SDLGuiTK_Widget *label1;


static void CreateWinLabel()
{

  win_label = SDLGuiTK_window_new();
  SDLGuiTK_window_set_title( win_label, "win_label" );
  SDLGuiTK_widget_set_size_request( win_label, 400, 150 );

  label1 = SDLGuiTK_label_new( "Nouveau label pour tester mais celui la doit depasser la taille d'une ligne." );
  SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_label), label1 );
    SDLGuiTK_misc_set_alignment( SDLGuiTK_MISC(label1), 0.2, 0.8);
  SDLGuiTK_widget_show( label1 );

  SDLGuiTK_widget_show( win_label );

  SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(label1), \
			   "clicked", \
			   (void *) Quit, (void *) 1 );

}

static void * TestQuit( SDLGuiTK_Widget *widget, void *data, void *event )
{

/*   SDLGuiTK_main_quit(); */
  if(test==0) {
    SDLGuiTK_widget_destroy( win_label );
    //SDLGuiTK_widget_hide( label1 );
    test=1;
  } else {
    CreateWinLabel();
    //SDLGuiTK_widget_show( label1 );
/*     SDLGuiTK_widget_show( win_widget ); */
    test=0;
  }
  printf( "TestQuit called on elements %d: hide \n", (int) data );
  return (void *) NULL;
}


static SDLGuiTK_Widget *win_button;
static SDLGuiTK_Widget *button1;

static void CreateWinButton()
{

  win_button = SDLGuiTK_window_new();
  SDLGuiTK_window_set_title( win_button, "win_button" );
  //SDLGuiTK_widget_set_size_request( win_button, 400, 150 );

  button1 = SDLGuiTK_radio_button_new_with_label( "Nouveau bouton pour tester." );
  SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_button), button1 );
  SDLGuiTK_widget_show( button1 );

  SDLGuiTK_widget_show( win_button );

  SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(button1), \
			   "clicked", \
			   (void *) TestQuit, (void *) 1 );

}

static SDLGuiTK_Widget *win_image;
static SDLGuiTK_Widget *image1;

static void CreateWinImage()
{

  win_image = SDLGuiTK_window_new();
  SDLGuiTK_window_set_title( win_image, "win_image" );
  SDLGuiTK_widget_set_size_request( win_image, 400, 150 );

  image1 = SDLGuiTK_image_new_from_file( "test.bmp" );
  SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_image), image1 );
  SDLGuiTK_widget_show( image1 );

  SDLGuiTK_widget_show( win_image );

}

static SDLGuiTK_Widget *win_scrollbar;
static SDLGuiTK_Widget *scrollbar1;
static SDLGuiTK_Adjustment *adjustment1;

static void CreateWinScrollbar()
{

  win_scrollbar = SDLGuiTK_window_new();
  SDLGuiTK_window_set_title( win_scrollbar, "win_scrollbar" );
  SDLGuiTK_widget_set_size_request( win_scrollbar, 400, 150 );

  adjustment1 = SDLGuiTK_adjustment_new (0.2, 0, 1, 0);
  scrollbar1 = SDLGuiTK_scrollbar_new (SDLGUITK_ORIENTATION_VERTICAL, adjustment1);
  SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_scrollbar), scrollbar1 );
  SDLGuiTK_widget_show( scrollbar1 );

  SDLGuiTK_widget_show( win_scrollbar );

}



int main(int argc, char *argv[])
{
/*   SDLGuiTK_Requisition req; */

  SDLGuiTK_init( argc, argv );

  CreateWinLabel();
  CreateWinButton();
  CreateWinImage();
  CreateWinScrollbar();

  SDLGuiTK_main();
  exit(0);
}
