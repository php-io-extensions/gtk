#include "runtime.h"

#ifdef GDK_WINDOWING_X11
#include <gdk/x11/gdkx.h>
#endif

#ifdef GDK_WINDOWING_WAYLAND
#include <gdk/wayland/gdkwayland.h>
#endif

#include "../stubs/GtkCss_arginfo.h"

void phpgtk_register_GtkCss(void)
{
	phpgtk_ce_GtkStyleProvider = register_class_GtkStyleProvider();
	phpgtk_ce_GtkStyleProvider->interface_gets_implemented = phpgtk_interface_native_only;

	phpgtk_ce_GtkCssProvider = register_class_GtkCssProvider(phpgtk_ce_GObject, phpgtk_ce_GtkStyleProvider);
	phpgtk_object_setup(phpgtk_ce_GtkCssProvider);
	phpgtk_map_gtype("GtkCssProvider", phpgtk_ce_GtkCssProvider);

	phpgtk_ce_GdkDisplay = register_class_GdkDisplay(phpgtk_ce_GObject);
	phpgtk_object_setup(phpgtk_ce_GdkDisplay);
	phpgtk_map_gtype("GdkDisplay", phpgtk_ce_GdkDisplay);

#ifdef GDK_WINDOWING_X11
	zend_class_entry *x11 = register_class_GdkX11Display(phpgtk_ce_GdkDisplay);
	phpgtk_object_setup(x11);
	phpgtk_map_gtype("GdkX11Display", x11);
#endif

#ifdef GDK_WINDOWING_WAYLAND
	zend_class_entry *wayland = register_class_GdkWaylandDisplay(phpgtk_ce_GdkDisplay);
	phpgtk_object_setup(wayland);
	phpgtk_map_gtype("GdkWaylandDisplay", wayland);
#endif
}

/* ---- GtkCssProvider ---------------------------------------------------- */

#define THIS_PROVIDER GTK_CSS_PROVIDER(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))

ZEND_METHOD(GtkCssProvider, new)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	phpgtk_box_gobject_full(return_value, gtk_css_provider_new());
}

ZEND_METHOD(GtkCssProvider, loadFromString)
{
	zend_string *css;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(css)
	ZEND_PARSE_PARAMETERS_END();

	gtk_css_provider_load_from_string(THIS_PROVIDER, ZSTR_VAL(css));
}

/* ---- GdkDisplay -------------------------------------------------------- */

ZEND_METHOD(GdkDisplay, getDefault)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	phpgtk_box_gobject(return_value, gdk_display_get_default());
}

ZEND_METHOD(GdkDisplay, sync)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	gdk_display_sync(GDK_DISPLAY(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS))));
}

ZEND_METHOD(GdkDisplay, getClipboard)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	phpgtk_box_gobject(return_value, gdk_display_get_clipboard(GDK_DISPLAY(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))));
}

#if GTK_CHECK_VERSION(4, 14, 0)
ZEND_METHOD(GdkDisplay, getDmabufFormats)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	/* The class is compiled against 4.14 headers; the GTK actually running may be older. */
	if (!PHPGTK_PROBE_OFF("gtk-version-4-14") && (gtk_check_version(4, 14, 0) != NULL)) {
		zend_value_error("GdkDisplay::getDmabufFormats() needs GTK 4.14 or newer, this is %u.%u", gtk_get_major_version(), gtk_get_minor_version()); /* binding:gtk-version-4-14 */
		RETURN_THROWS();
	}

	phpgtk_box_dmabuf_formats(return_value, gdk_display_get_dmabuf_formats(GDK_DISPLAY(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))));
}
#endif

/* ---- style context functions (declared in gtk.stub.php) --------------- */

ZEND_FUNCTION(gtk_style_context_add_provider_for_display)
{
	zend_object *display;
	zend_object *provider;
	guint priority;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJ_OF_CLASS(display, phpgtk_ce_GdkDisplay)
		Z_PARAM_OBJ_OF_CLASS(provider, phpgtk_ce_GObject)
		PHPGTK_PARAM_GUINT(priority)
	ZEND_PARSE_PARAMETERS_END();
	PHPGTK_REQUIRE_MAIN_THREAD();

	gtk_style_context_add_provider_for_display(GDK_DISPLAY(PHPGTK_PTR(display)), GTK_STYLE_PROVIDER(PHPGTK_PTR(provider)), priority);
}

ZEND_FUNCTION(gtk_style_context_remove_provider_for_display)
{
	zend_object *display;
	zend_object *provider;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(display, phpgtk_ce_GdkDisplay)
		Z_PARAM_OBJ_OF_CLASS(provider, phpgtk_ce_GObject)
	ZEND_PARSE_PARAMETERS_END();
	PHPGTK_REQUIRE_MAIN_THREAD();

	gtk_style_context_remove_provider_for_display(GDK_DISPLAY(PHPGTK_PTR(display)), GTK_STYLE_PROVIDER(PHPGTK_PTR(provider)));
}

#ifdef GDK_WINDOWING_X11
ZEND_METHOD(GdkX11Display, getXdisplay)
{
	ZEND_PARSE_PARAMETERS_NONE();

	/* Deprecated in GTK 4.18, still in its headers. */
	G_GNUC_BEGIN_IGNORE_DEPRECATIONS
	RETURN_LONG((zend_long) (uintptr_t) gdk_x11_display_get_xdisplay(GDK_X11_DISPLAY(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))));
	G_GNUC_END_IGNORE_DEPRECATIONS
}
#endif

#ifdef GDK_WINDOWING_WAYLAND
ZEND_METHOD(GdkWaylandDisplay, getWlDisplay)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) (uintptr_t) gdk_wayland_display_get_wl_display(GDK_WAYLAND_DISPLAY(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))));
}
#endif
