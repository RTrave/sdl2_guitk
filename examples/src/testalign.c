#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL_guitk.h>
#include <SDL2/SDL_guitk_main.h>


static SDLGuiTK_Widget *win_widget;
static SDLGuiTK_Widget *align1;
static SDLGuiTK_Widget *label1;

static void * TestEnter( SDLGuiTK_Widget *widget, void *data )
{
  //SDLGuiTK_widget_show( align1 );
/*   SDLGuiTK_widget_show( label1 ); */
  printf( "TestEnter called on elements %d: show\n", (int) data );
  return (void *) NULL;
}

static void * TestLeave( SDLGuiTK_Widget *widget, void *data )
{
  SDLGuiTK_widget_hide( align1 );
/*   SDLGuiTK_widget_hide( label1 ); */
  printf( "TestLeave called on elements %d: hide\n", (int) data );
  return (void *) NULL;
}

int main(int argc, char *argv[])
{
/*   SDLGuiTK_Requisition req; */

  SDLGuiTK_init( argc, argv );

  win_widget = SDLGuiTK_window_new();
  SDLGuiTK_window_set_title( win_widget, "First window 1 !" );
/*   req.width = 300; */
/*   req.height = 100; */
/*   SDLGuiTK_widget_size_request( win_widget, &req ); */
 SDLGuiTK_container_set_border_width( SDLGuiTK_CONTAINER(win_widget), 5 );
  SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(win_widget), \
			   "enter", \
			   (void *) TestEnter, (void *) 1 );
  SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(win_widget), \
			   "leave", \
			   (void *) TestLeave, (void *) 1 );
  SDLGuiTK_widget_show( win_widget );


  align1 = SDLGuiTK_alignment_new( 1.0, 1.0, 0.0, 0.0 );
  SDLGuiTK_container_set_border_width( SDLGuiTK_CONTAINER(align1), 5 );
  SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_widget), align1 );
SDLGuiTK_widget_show( align1 );

  label1 = SDLGuiTK_label_new( "Nouveau label pour tester ." );
  SDLGuiTK_container_add( SDLGuiTK_CONTAINER(align1), label1 );
/*   SDLGuiTK_misc_set_alignment( SDLGuiTK_MISC(label1), 0.5, 0.5 ); */
  SDLGuiTK_widget_show( label1 );

  SDLGuiTK_main();

  exit(0);
}
