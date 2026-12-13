/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: ad542adc10d7b141b42e810a9941e1eea8357d7b */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_GdkSurface_getWidth, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_GdkSurface_getHeight arginfo_class_GdkSurface_getWidth

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_GdkSurface_getScale, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#if defined(GDK_WINDOWING_MACOS)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_GdkMacosSurface_getNativeWindow, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()
#endif

#if defined(GDK_WINDOWING_X11)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_GdkX11Surface_getXid, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()
#endif

#if defined(GDK_WINDOWING_WAYLAND)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_GdkWaylandSurface_getWlSurface, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()
#endif

ZEND_METHOD(GdkSurface, getWidth);
ZEND_METHOD(GdkSurface, getHeight);
ZEND_METHOD(GdkSurface, getScale);
#if defined(GDK_WINDOWING_MACOS)
ZEND_METHOD(GdkMacosSurface, getNativeWindow);
#endif
#if defined(GDK_WINDOWING_X11)
ZEND_METHOD(GdkX11Surface, getXid);
#endif
#if defined(GDK_WINDOWING_WAYLAND)
ZEND_METHOD(GdkWaylandSurface, getWlSurface);
#endif

static const zend_function_entry class_GdkSurface_methods[] = {
	ZEND_ME(GdkSurface, getWidth, arginfo_class_GdkSurface_getWidth, ZEND_ACC_PUBLIC)
	ZEND_ME(GdkSurface, getHeight, arginfo_class_GdkSurface_getHeight, ZEND_ACC_PUBLIC)
	ZEND_ME(GdkSurface, getScale, arginfo_class_GdkSurface_getScale, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

#if defined(GDK_WINDOWING_MACOS)
static const zend_function_entry class_GdkMacosSurface_methods[] = {
	ZEND_ME(GdkMacosSurface, getNativeWindow, arginfo_class_GdkMacosSurface_getNativeWindow, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};
#endif

#if defined(GDK_WINDOWING_X11)
static const zend_function_entry class_GdkX11Surface_methods[] = {
	ZEND_ME(GdkX11Surface, getXid, arginfo_class_GdkX11Surface_getXid, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};
#endif

#if defined(GDK_WINDOWING_WAYLAND)
static const zend_function_entry class_GdkWaylandSurface_methods[] = {
	ZEND_ME(GdkWaylandSurface, getWlSurface, arginfo_class_GdkWaylandSurface_getWlSurface, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};
#endif

static zend_class_entry *register_class_GdkSurface(zend_class_entry *class_entry_GObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "GdkSurface", class_GdkSurface_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_GObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

#if defined(GDK_WINDOWING_MACOS)
static zend_class_entry *register_class_GdkMacosSurface(zend_class_entry *class_entry_GdkSurface)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "GdkMacosSurface", class_GdkMacosSurface_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_GdkSurface, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
#endif

#if defined(GDK_WINDOWING_X11)
static zend_class_entry *register_class_GdkX11Surface(zend_class_entry *class_entry_GdkSurface)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "GdkX11Surface", class_GdkX11Surface_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_GdkSurface, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
#endif

#if defined(GDK_WINDOWING_WAYLAND)
static zend_class_entry *register_class_GdkWaylandSurface(zend_class_entry *class_entry_GdkSurface)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "GdkWaylandSurface", class_GdkWaylandSurface_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_GdkSurface, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
#endif
