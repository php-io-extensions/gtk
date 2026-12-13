PHP_ARG_ENABLE([gtk],
  [whether to enable gtk support],
  [AS_HELP_STRING([--enable-gtk], [Enable GTK 4 bindings])],
  [no])

PHP_ARG_ENABLE([gtk-probes],
  [whether to build the gtk probe switch],
  [AS_HELP_STRING([--enable-gtk-probes],
    [Build the PHPGTK_PROBE_OFF switch that tests/Probes drives: env PHPGTK_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_GTK" != "no"; then
  if test "$PHP_GTK_PROBES" != "no"; then
    AC_DEFINE([PHPGTK_PROBES], [1], [Kept refusal sites can be turned off through env PHPGTK_PROBE_OFF])
  fi

  PKG_CHECK_MODULES([GTK], [gtk4 >= 4.12 glib-2.0 >= 2.74 gio-unix-2.0])
  PHP_EVAL_INCLINE([$GTK_CFLAGS])
  PHP_EVAL_LIBLINE([$GTK_LIBS], [GTK_SHARED_LIBADD])

  dnl GDK's X11 and Wayland backend headers include Xlib and wayland-client: their flags come with them.
  PKG_CHECK_EXISTS([gtk4-x11], [
    PKG_CHECK_MODULES([GTK_X11], [gtk4-x11])
    PHP_EVAL_INCLINE([$GTK_X11_CFLAGS])
    PHP_EVAL_LIBLINE([$GTK_X11_LIBS], [GTK_SHARED_LIBADD])
  ])
  PKG_CHECK_EXISTS([gtk4-wayland], [
    PKG_CHECK_MODULES([GTK_WAYLAND], [gtk4-wayland])
    PHP_EVAL_INCLINE([$GTK_WAYLAND_CFLAGS])
    PHP_EVAL_LIBLINE([$GTK_WAYLAND_LIBS], [GTK_SHARED_LIBADD])
  ])
  PHP_SUBST([GTK_SHARED_LIBADD])

  PHP_NEW_EXTENSION([gtk],
    [src/gtk.c src/runtime.c src/GObject.c src/GApplication.c src/GtkApplication.c src/GMainContext.c src/GVariant.c src/GDateTime.c src/GtkWidget.c src/GtkConstraint.c src/GtkEventController.c src/GtkCss.c src/GdkSurface.c src/GdkGLContext.c src/GtkGLArea.c src/GdkTexture.c src/GtkControls.c src/GtkText.c src/GtkColumnView.c src/GtkVideo.c src/GtkWindow.c src/GtkUriLauncher.c src/GtkDialogs.c src/GMenu.c src/GAction.c src/Pango.c src/GSettings.c],
    [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi
