#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL2/SDL_guitk.h>
#include <SDL2/SDL_guitk_main.h>


static SDLGuiTK_Widget *win_widget;
static SDLGuiTK_Widget *box1;
static SDLGuiTK_Widget *label1;
static SDLGuiTK_Widget *box2;
static SDLGuiTK_Widget *menu1;
static SDLGuiTK_Widget *menuitem[3];
static SDLGuiTK_Widget *button1;
static SDLGuiTK_Widget *button0;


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

static void * TestSelect( SDLGuiTK_Widget *widget, void *data )
{
  SDLGuiTK_menuitem_select( SDLGuiTK_MENUITEM(menuitem[1]) );
  printf( "TestSelect called on elements %d: hide \n", (int) data );
  return (void *) NULL;
}


int main(int argc, char *argv[])
{
/*   SDLGuiTK_Requisition req; */
  char tmpstr[256], name[256], *argv1[4];
  char tmpstr1[256], tmpstr2[256];

  SDLGuiTK_init( argc, argv );
/*   strcpy( name, "testbutton" ); */
/*   argv1[0] = &name[0]; */
/*   strcpy( tmpstr, "--width=1280" ); */
/*   argv1[1] = &tmpstr[0]; */
/*   strcpy( tmpstr1, "--height=960" ); */
/*   argv1[2] = &tmpstr1[0]; */
/*   strcpy( tmpstr2, "-f" ); */
/*   argv1[3] = &tmpstr2[0]; */
/*   SDLGuiTK_init( 4, argv1 ); */

  win_widget = SDLGuiTK_window_new();
  SDLGuiTK_window_set_title( win_widget, "First window 1 !" );
/*   req.width = 400; */
/*   req.height = 200; */
  SDLGuiTK_widget_set_size_request( win_widget, 400, 250 );
  SDLGuiTK_widget_show( win_widget );
/*   SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(win_widget), \ */
/* 			   "enter", \ */
/* 			   TestEnter, (void *) 1 ); */
/*   SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(win_widget), \ */
/* 			   "leave", \ */
/* 			   TestLeave, (void *) 1 ); */

  box1 = SDLGuiTK_vbox_new();
/*   SDLGuiTK_box_set_homogeneous( SDLGuiTK_BOX(box1), SDL_TRUE ); */
/*   SDLGuiTK_box_set_spacing( SDLGuiTK_BOX(box1), 5 ); */
/*   SDLGuiTK_container_set_border_width( SDLGuiTK_CONTAINER(box1), 10 ); */
  SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_widget), box1 );
  SDLGuiTK_widget_show( box1 );

  label1 = SDLGuiTK_label_new( "Nouveau label pour tester mais celiu la doit depasser la taille d'une ligne. Donc en faire 2 ou 3." );
  SDLGuiTK_box_pack_start( SDLGuiTK_BOX(box1), label1, SDL_TRUE, SDL_FALSE, 0 );
  SDLGuiTK_widget_show( label1 );

  box2 = SDLGuiTK_hbox_new();
  //SDLGuiTK_box_set_homogeneous( SDLGuiTK_BOX(box2), SDL_TRUE );
/*   SDLGuiTK_box_set_spacing( SDLGuiTK_BOX(box2), 5 ); */
/*   SDLGuiTK_container_set_border_width( SDLGuiTK_CONTAINER(box2), 10 ); */
/*   SDLGuiTK_container_add( SDLGuiTK_CONTAINER(win_widget), box2 ); */
  SDLGuiTK_box_pack_start( SDLGuiTK_BOX(box1), box2, SDL_FALSE, SDL_FALSE, 0 );
  SDLGuiTK_widget_show( box2 );

  menu1 = SDLGuiTK_menu_new();
  SDLGuiTK_box_pack_start( SDLGuiTK_BOX(box2), menu1, SDL_TRUE, SDL_TRUE, 10 );
  SDLGuiTK_widget_show( menu1 );
  menuitem[0] = SDLGuiTK_menuitem_new_with_label("Test");
  SDLGuiTK_menu_shell_append( SDLGuiTK_MENU(menu1), menuitem[0] );
  SDLGuiTK_widget_show( menuitem[0] );
  menuitem[1] = SDLGuiTK_menuitem_new_with_label("Test1");
  SDLGuiTK_menu_shell_append( SDLGuiTK_MENU(menu1), menuitem[1] );
  SDLGuiTK_widget_show( menuitem[1] );
  menuitem[2] = SDLGuiTK_menuitem_new_with_label("Test2");
  SDLGuiTK_menu_shell_append( SDLGuiTK_MENU(menu1), menuitem[2] );
  SDLGuiTK_widget_show( menuitem[2] );

  button0 = SDLGuiTK_button_new_with_label( "Select 1" );
/*   SDLGuiTK_misc_set_padding( SDLGuiTK_MISC(button1), 15, 15 ); */
  SDLGuiTK_box_pack_start( SDLGuiTK_BOX(box2), button0, SDL_FALSE, SDL_FALSE, 10 );
    
  SDLGuiTK_widget_show( button0 );

  SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(button0), \
			   "clicked", \
			   (void *) TestSelect, (void *) 2 );

  button1 = SDLGuiTK_button_new_with_label( "Quit" );
/*   SDLGuiTK_misc_set_padding( SDLGuiTK_MISC(button1), 15, 15 ); */
  SDLGuiTK_box_pack_start( SDLGuiTK_BOX(box2), button1, SDL_FALSE, SDL_FALSE, 10 );
  SDLGuiTK_widget_show( button1 );

  SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(button1), \
			   "clicked", \
			   (void *) TestQuit, (void *) 2 );

/*   SDLGuiTK_signal_connect( SDLGuiTK_OBJECT(label2), \ */
/* 			   "leave", \ */
/* 			   TestLeave, (void *) 2 ); */

  SDLGuiTK_main();


/*   int i; */
/*   SDLGuiTK_Context *context; */
/*   SDLGuiTK_Widget *button_box; */

/*   context = SDLGuiTK_context_init(); */
/*   win_widget = SDLGuiTK_window_new(); */
/*   SDLGuiTK_window_set_title( win_widget, "First window 1 !" ); */

/*   label1 = SDLGuiTK_label_new( "� First label with a long string to see ... well, and blabla First label with a long string to see ... well, and blabla First label with a long string to see ... well, and blabla " ); */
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
