#import <MulleGLFW/MulleGLFW.h>
#import <GLFW/glfw3.h>

#include <string.h>


static int   check_invalid_frame( int width, int height)
{
   const struct GLFWWindowError   *error;
   GLFWOSWindow                   *window;

   window = [GLFWOSWindow windowWithFrame:CGRectMake( 0.0, 0.0, (double) width, (double) height)
                          titleUTF8String:"invalid"
                                styleMask:UIWindowStyleBare|UIWindowStyleHidden
                            graphicsHints:GLFWGraphicsHintsDefault];
   if( window)
   {
      mulle_printf( "accepted %dx%d\n", width, height);
      [window mullePerformFinalize];
      return( 1);
   }

   error = [GLFWOSWindow lastWindowError];
   if( ! error)
   {
      mulle_printf( "missing lastWindowError for %dx%d\n", width, height);
      return( 1);
   }

   if( error->code != 65540
       || error->frame.origin.x != 0.0
       || error->frame.origin.y != 0.0
       || error->frame.size.width != (double) width
       || error->frame.size.height != (double) height
       || error->styleMask != (UIWindowStyleBare|UIWindowStyleHidden)
       || strcmp( error->titleUTF8String, "invalid"))
   {
      mulle_printf( "unexpected error for %dx%d: code=%d frame=%.0fx%.0f title=\"%s\"\n",
                    width,
                    height,
                    error->code,
                    error->frame.size.width,
                    error->frame.size.height,
                    error->titleUTF8String);
      return( 1);
   }

   mulle_printf( "rejected %dx%d\n", width, height);
   return( 0);
}


int   main( void)
{
   int   rval;

   if( ! glfwInit())
   {
      mulle_printf( "glfwInit failed\n");
      return( 2);
   }

   rval = 0;
   rval |= check_invalid_frame( 0, 0);
   rval |= check_invalid_frame( 0, 128);
   rval |= check_invalid_frame( 128, 0);
   glfwTerminate();

   return( rval);
}
