<?php

/** @generate-class-entries */

/**
 * @not-serializable
 */
class GdkSurface extends GObject
{
    public function getWidth(): int {}

    public function getHeight(): int {}

    /** gdk_surface_get_scale (GTK 4.12): the fractional scale; getScaleFactor() rounds it up. */
    public function getScale(): float {}
}

#if defined(GDK_WINDOWING_MACOS)
/**
 * @not-serializable
 */
class GdkMacosSurface extends GdkSurface
{
    /** gdk_macos_surface_get_native_window (GTK 4.8): the address of the surface's NSWindow. */
    public function getNativeWindow(): int {}
}
#endif

#if defined(GDK_WINDOWING_X11)
/**
 * @not-serializable
 */
class GdkX11Surface extends GdkSurface
{
    /** gdk_x11_surface_get_xid: the X11 window id of the surface. */
    public function getXid(): int {}
}
#endif

#if defined(GDK_WINDOWING_WAYLAND)
/**
 * @not-serializable
 */
class GdkWaylandSurface extends GdkSurface
{
    /** gdk_wayland_surface_get_wl_surface: the address of the surface's wl_surface. */
    public function getWlSurface(): int {}
}
#endif
