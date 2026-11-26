#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL_guitk.h>
#include <SDL2/SDL_guitk_main.h>



static SDLGuiTK_Widget *win_widget;
static SDLGuiTK_Widget *label1;
static SDLGuiTK_Widget *win2_widget;
static SDLGuiTK_Widget *label2;

    SDLGuiTK_Widget * win, *label_test, *button;
    SDLGuiTK_Builder * builder;
    SDLGuiTK_Widget * win2=NULL, * pbar, * sbar;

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

static char data_test[32];

static void * Quit( SDLGuiTK_Signal * signal, void *data)
{
  printf( "Quit called on element: %s \n", (char*) data );
  SDLGuiTK_main_quit();
  return (void *) NULL;
}

static void * PBarChange( SDLGuiTK_Signal * signal, void *data)
{
  printf( "PBarChange called on element: %s \n", (char*) data );
  SDLGuiTK_Adjustment * adjustment = SDLGuiTK_scrollbar_get_adjustment (SDLGuiTK_SCROLLBAR(sbar));
    double fraction = SDLGuiTK_adjustment_get_fraction (adjustment);
    SDLGuiTK_progress_bar_set_fraction (SDLGuiTK_PROGRESSBAR(pbar), fraction);
  return (void *) NULL;
}


static void CreateWin()
{
  win_widget = SDLGuiTK_window_new();
  //SDLGuiTK_window_set_title( win_widget, "First window 1 !" );
/*   req.width = 400; */
/*   req.height = 150; */
  SDLGuiTK_widget_set_size_request( win_widget, 400, 150 );

  label1 = SDLGuiTK_button_new_with_label( "Nouveau label pour tester mais celiu la doit depasser la taille d'une ligne." );
  SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_widget), label1 );
/*   SDLGuiTK_misc_set_alignment( SDLGuiTK_MISC(label1), 0.0, 1.0 ); */
/*   SDLGuiTK_misc_set_padding( SDLGuiTK_MISC(label1), 20, 10 ); */
  SDLGuiTK_widget_show( label1 );

  SDLGuiTK_widget_show( win_widget );

  SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(label1), \
			   "clicked", \
			   Quit, (void *) &data_test[0] );


  
}

static void * TestQuit( SDLGuiTK_Signal * signal, void *data )
{

/*   SDLGuiTK_main_quit(); */
  if(test==0) {
    SDLGuiTK_widget_destroy( win2 );
/*     SDLGuiTK_widget_hide( win_widget ); */
    test=1;
  } else {
    //CreateWin();
/*     SDLGuiTK_widget_show( win_widget ); */
    test=0;
  }
  printf( "TestQuit called on elements %s: hide \n", (char*) data );
  return (void *) NULL;
}

int main(int argc, char *argv[])
{
/*   SDLGuiTK_Requisition req; */
  SDLGuiTK_init( argc, argv );

  //CreateWin();

/*
  SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(label2), \
			   "clicked", \
			   TestQuit, (void *) 2 );
*/

    builder = SDLGuiTK_builder_new_from_file("testgladexml.glade");
    win = SDLGuiTK_builder_get_widget (builder, "TestWindow1");
    SDLGuiTK_widget_set_size_request( win, 400, 300 );
    SDLGuiTK_widget_show (win);
    label_test = SDLGuiTK_builder_get_widget (builder, "labeltest");
    printf("TEST: %s\n", SDLGuiTK_widget_get_tooltip_text(label_test));
    button = SDLGuiTK_builder_get_widget (builder, "QuitButton");
    strcpy(data_test, "Data Test !!!");
    SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(button), \
			   "clicked", \
			   Quit, (void *) data_test );

        win2 = SDLGuiTK_builder_get_widget (builder, "TestWindow2");
    SDLGuiTK_widget_show (win2);
    button = SDLGuiTK_builder_get_widget (builder, "Win2Button");
    SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(button), \
			   "clicked", \
			   TestQuit, (void *) data_test );

    pbar = SDLGuiTK_builder_get_widget (builder, "PBarTest");
    sbar = SDLGuiTK_builder_get_widget (builder, "SBarTest");
  SDLGuiTK_Adjustment * adjustment = SDLGuiTK_scrollbar_get_adjustment (SDLGuiTK_SCROLLBAR(sbar));
    SDLGuiTK_signal_connect( SDLGuiTK_ADJUSTMENT(adjustment), \
			   "value-changed", \
			   PBarChange, (void *) NULL );

    SDLGuiTK_Widget * win3 = SDLGuiTK_builder_get_widget (builder, "TestWindow3");
    SDLGuiTK_widget_show (win3);
    
    SDLGuiTK_Widget * win4 = SDLGuiTK_builder_get_widget (builder, "TestWindow4");
    SDLGuiTK_widget_show (win4);
    
    SDLGuiTK_Widget * win5 = SDLGuiTK_builder_get_widget (builder, "TestWindow5");
    SDLGuiTK_widget_show (win5);
    
    SDLGuiTK_main();


/*   int i; */
/*   SDLGuiTK_Context *context; */
/*   SDLGuiTK_Widget *button_box; */

/*   context = SDLGuiTK_context_init(); */
/*   win_widget = SDLGuiTK_window_new(); */
/*   SDLGuiTK_window_set_title( win_widget, "First window 1 !" ); */

/*   label1 = SDLGuiTK_label_new( "é First label with a long string to see ... well, and blabla First label with a long string to see ... well, and blabla First label with a long string to see ... well, and blabla " ); */
/*   SDLGuiTK_window_add( win_widget, label1 ); */
/*   SDLGuiTK_widget_show( label1 ); */

/*   label2 = SDLGuiTK_label_new( "Second label !" ); */
/*   SDLGuiTK_window_add( win_widget, label2 ); */
/*   SDLGuiTK_widget_show( label2 ); */

/*   button_box = SDLGuiTK_hbox_new(); */
/*   SDLGuiTK_window_add( win_widget, button_box ); */

/*   button1 = SDLGuiTK_button_new_with_label( "  - button 1 -  " ); */
/*   SDLGuiTK_box_pack_start( SDLGuiTK_BOX(button_box), button1 ); */
/*   SDLGuiTK_widget_show( button1 ); */
/*   SDLGuiTK_signal_connect( button1, "clicked", TestFct, (void *) 0 ); */
/*   SDLGuiTK_signal_connect( button1, "pressed", TestFct, (void *) 1 ); */

/*   SDLGuiTK_widget_show( win_widget ); */

/*   button2 = SDLGuiTK_button_new_with_label( "  - button 2 longer -  " ); */
/*   SDLGuiTK_box_pack_start( SDLGuiTK_BOX(button_box), button2 ); */
/*   SDLGuiTK_widget_show( button2 ); */
/*   SDLGuiTK_signal_connect( button2, "pressed", TestFct, (void *) 2 ); */

/*   SDLGuiTK_context_main(); */

/*   for( i=0; i<=5; i++ ) { */
/*     SDL_Delay(1000); */
/*   } */

/*   SDLGuiTK_window_set_title( win_widget, "First window 2 !" ); */

/*   for( i=0; i<=10; i++ ) { */
/*     SDL_Delay(1000); */
/*   } */

/*   if( n_window!=NULL ) { */
/*     SDLGuiTK_widget_destroy( n_window ); */
/*   } */

/*   SDL_Delay(2000); */

  exit(0);
}
