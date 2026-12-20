#include "runtime.h"

#ifdef GDK_WINDOWING_MACOS
#include <gdk/macos/gdkmacos.h>
#endif

#ifdef GDK_WINDOWING_X11
#include <gdk/x11/gdkx.h>
#endif

#ifdef GDK_WINDOWING_WAYLAND
#include <gdk/wayland/gdkwayland.h>
#endif

#include "../stubs/GdkSurface_arginfo.h"

void phpgtk_register_GdkSurface(void)
{
	phpgtk_ce_GdkSurface = register_class_GdkSurface(phpgtk_ce_GObject);
	phpgtk_object_setup(phpgtk_ce_GdkSurface);
	phpgtk_map_gtype("GdkSurface", phpgtk_ce_GdkSurface);

#ifdef GDK_WINDOWING_MACOS
	zend_class_entry *macos = register_class_GdkMacosSurface(phpgtk_ce_GdkSurface);
	phpgtk_object_setup(macos);
	phpgtk_map_gtype("GdkMacosSurface", macos);
#endif

#ifdef GDK_WINDOWING_X11
	zend_class_entry *x11 = register_class_GdkX11Surface(phpgtk_ce_GdkSurface);
	phpgtk_object_setup(x11);
	phpgtk_map_gtype("GdkX11Surface", x11);
#endif

#ifdef GDK_WINDOWING_WAYLAND
	zend_class_entry *wayland = register_class_GdkWaylandSurface(phpgtk_ce_GdkSurface);
	phpgtk_object_setup(wayland);
	phpgtk_map_gtype("GdkWaylandSurface", wayland);
#endif
}

#define THIS_SURFACE GDK_SURFACE(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))

ZEND_METHOD(GdkSurface, getWidth)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(gdk_surface_get_width(THIS_SURFACE));
}

ZEND_METHOD(GdkSurface, getHeight)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(gdk_surface_get_height(THIS_SURFACE));
}

ZEND_METHOD(GdkSurface, getScale)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_DOUBLE(gdk_surface_get_scale(THIS_SURFACE));
}

#ifdef GDK_WINDOWING_MACOS
ZEND_METHOD(GdkMacosSurface, getNativeWindow)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) (uintptr_t) gdk_macos_surface_get_native_window(GDK_MACOS_SURFACE(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))));
}
#endif

#ifdef GDK_WINDOWING_X11
ZEND_METHOD(GdkX11Surface, getXid)
{
	ZEND_PARSE_PARAMETERS_NONE();

	/* Deprecated in GTK 4.18, still in its headers. */
	G_GNUC_BEGIN_IGNORE_DEPRECATIONS
	RETURN_LONG((zend_long) gdk_x11_surface_get_xid(GDK_X11_SURFACE(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))));
	G_GNUC_END_IGNORE_DEPRECATIONS
}
#endif

#ifdef GDK_WINDOWING_WAYLAND
ZEND_METHOD(GdkWaylandSurface, getWlSurface)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) (uintptr_t) gdk_wayland_surface_get_wl_surface(GDK_WAYLAND_SURFACE(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))));
}
#endif
