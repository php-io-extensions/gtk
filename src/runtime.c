#include "runtime.h"
#include "php_network.h"

#if __has_include("ext/sockets/php_sockets.h")
/* A PHP that builds ext/sockets shared (Debian and Ubuntu packages) leaves HAVE_SOCKETS out of
 * php_config.h, and php_sockets.h declares php_socket only under it. Socket objects are found
 * by class name at run time, so the struct is all this file needs from the header. */
# ifndef HAVE_SOCKETS
#  define HAVE_SOCKETS 1
# endif
# include "ext/sockets/php_sockets.h"
# define PHPGTK_HAVE_SOCKETS 1
#endif

#ifdef __APPLE__
# include <pthread.h>
#else
# include <sys/syscall.h>
# include <unistd.h>
#endif

static zend_object_handlers phpgtk_handlers;

/* GType name => PHP class, for boxing an instance as its nearest bound class. */
static HashTable phpgtk_gtypes;
static bool phpgtk_gtypes_ready = false;

static zend_object *phpgtk_create_object(zend_class_entry *ce)
{
	phpgtk_object *intern = zend_object_alloc(sizeof(phpgtk_object), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = &phpgtk_handlers;

	return &intern->std;
}

static void phpgtk_free_object(zend_object *object)
{
	phpgtk_object *intern = phpgtk_object_from(object);

	if (intern->ptr != NULL) {
		zend_hash_index_del(&PHPGTK_G(boxes), (zend_ulong) (uintptr_t) intern->ptr);

		switch (intern->kind) {
			case PHPGTK_GOBJECT:
				g_object_unref(intern->ptr);
				break;
			case PHPGTK_MAIN_CONTEXT:
				g_main_context_unref((GMainContext *) intern->ptr);
				break;
			case PHPGTK_VARIANT:
				g_variant_unref((GVariant *) intern->ptr);
				break;
			case PHPGTK_DATE_TIME:
				g_date_time_unref((GDateTime *) intern->ptr);
				break;
			case PHPGTK_EVENT:
				gdk_event_unref((GdkEvent *) intern->ptr);
				break;
			case PHPGTK_TEXT_ITER:
				g_object_unref(((phpgtk_text_iter *) intern->ptr)->buffer);
				g_free(intern->ptr);
				break;
			case PHPGTK_DMABUF_FORMATS:
#if GTK_CHECK_VERSION(4, 14, 0)
				gdk_dmabuf_formats_unref((GdkDmabufFormats *) intern->ptr);
#endif
				break;
			case PHPGTK_BYTES:
				g_bytes_unref((GBytes *) intern->ptr);
				break;
			case PHPGTK_CAIRO_REGION:
				cairo_region_destroy((cairo_region_t *) intern->ptr);
				break;
			case PHPGTK_PARAM_SPEC:
				g_param_spec_unref((GParamSpec *) intern->ptr);
				break;
			case PHPGTK_SCROLL_INFO:
				gtk_scroll_info_unref((GtkScrollInfo *) intern->ptr);
				break;
			case PHPGTK_CONTENT_FORMATS:
				gdk_content_formats_unref((GdkContentFormats *) intern->ptr);
				break;
			case PHPGTK_FILE_LIST:
				g_boxed_free(GDK_TYPE_FILE_LIST, intern->ptr);
				break;
			case PHPGTK_SETTINGS_SCHEMA_SOURCE:
				g_settings_schema_source_unref((GSettingsSchemaSource *) intern->ptr);
				break;
			case PHPGTK_SETTINGS_SCHEMA:
				g_settings_schema_unref((GSettingsSchema *) intern->ptr);
				break;
		}

		intern->ptr = NULL;
	}

	zend_object_std_dtor(object);
}

void phpgtk_object_setup(zend_class_entry *ce)
{
	static bool handlers_ready = false;

	if (!handlers_ready) {
		memcpy(&phpgtk_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
		phpgtk_handlers.offset = offsetof(phpgtk_object, std);
		phpgtk_handlers.free_obj = phpgtk_free_object;
		phpgtk_handlers.clone_obj = NULL;
		phpgtk_handlers.compare = zend_objects_not_comparable;
		handlers_ready = true;
	}

	ce->create_object = phpgtk_create_object;
	ce->default_object_handlers = &phpgtk_handlers;

	/* Inheriting an interface method marks the class implicitly abstract until the engine verifies it, which
	 * it does for user classes only. The interfaces' methods carry bodies (phpgtk_interface_bodies), so a
	 * class with no abstract method left is concrete, as zend_verify_abstract_class() decides for user classes. */
	zend_function *fn;
	ZEND_HASH_FOREACH_PTR(&ce->function_table, fn) {
		if (fn->common.fn_flags & ZEND_ACC_ABSTRACT) {
			return;
		}
	} ZEND_HASH_FOREACH_END();
	ce->ce_flags &= ~ZEND_ACC_IMPLICIT_ABSTRACT_CLASS;
}

void phpgtk_interface_bodies(zend_class_entry *iface, const phpgtk_interface_method *bodies)
{
	for (const phpgtk_interface_method *body = bodies; body->name != NULL; body++) {
		zend_function *fn = zend_hash_str_find_ptr_lc(&iface->function_table, body->name, strlen(body->name));

		ZEND_ASSERT(fn != NULL && fn->type == ZEND_INTERNAL_FUNCTION);
		fn->internal_function.handler = body->handler;
		fn->common.fn_flags &= ~ZEND_ACC_ABSTRACT;
	}
}

int phpgtk_interface_native_only(zend_class_entry *iface, zend_class_entry *ce)
{
	/* The extension's own class, being registered. */
	if (ce->type == ZEND_INTERNAL_CLASS && ce->create_object == phpgtk_create_object) {
		return SUCCESS;
	}

	/* A PHP subclass holds its nearest bound class's native object: it implements the interface only
	 * when that class does. */
	zend_class_entry *bound = ce->parent;
	while (bound != NULL && bound->type != ZEND_INTERNAL_CLASS) {
		bound = bound->parent;
	}
	if (bound != NULL && bound->create_object == phpgtk_create_object && instanceof_function(bound, iface)) {
		return SUCCESS;
	}

	/* The engine's own wording for an interface a class may not implement (Throwable, Traversable). */
	zend_error_noreturn(E_ERROR, "%s %s cannot implement interface %s: it stands for a native GType, which only the extension's GObject classes hold",
		zend_get_object_type_uc(ce), ZSTR_VAL(ce->name), ZSTR_VAL(iface->name));
	return FAILURE;
}

void phpgtk_map_gtype(const char *type_name, zend_class_entry *ce)
{
	if (!phpgtk_gtypes_ready) {
		zend_hash_init(&phpgtk_gtypes, 16, NULL, NULL, 1);
		phpgtk_gtypes_ready = true;
	}

	zend_hash_str_update_ptr(&phpgtk_gtypes, type_name, strlen(type_name), ce);
}

static bool phpgtk_box_existing(zval *rv, const void *ptr)
{
	zend_object *existing = zend_hash_index_find_ptr(&PHPGTK_G(boxes), (zend_ulong) (uintptr_t) ptr);

	if (existing == NULL) {
		return false;
	}

	ZVAL_OBJ_COPY(rv, existing);
	return true;
}

static void phpgtk_box_new(zval *rv, zend_class_entry *ce, void *referenced, phpgtk_kind kind)
{
	zend_object *object = phpgtk_create_object(ce);
	phpgtk_object *intern = phpgtk_object_from(object);

	intern->ptr = referenced;
	intern->kind = kind;
	zend_hash_index_add_new_ptr(&PHPGTK_G(boxes), (zend_ulong) (uintptr_t) referenced, object);

	ZVAL_OBJ(rv, object);
}

static guint *phpgtk_buffer_generation(GtkTextBuffer *buffer);

static void phpgtk_box_gobject_ref(zval *rv, gpointer object, bool sink);

/* Takes PHP's own reference (sinking a floating one); the caller keeps whatever it held. */
void phpgtk_box_gobject(zval *rv, gpointer object)
{
	phpgtk_box_gobject_ref(rv, object, true);
}

/* Takes PHP's own reference and leaves a floating one floating: the object belongs to another extension, which keeps the reference it holds. */
void phpgtk_box_gobject_foreign(zval *rv, gpointer object)
{
	phpgtk_box_gobject_ref(rv, object, false);
}

static void phpgtk_box_gobject_ref(zval *rv, gpointer object, bool sink)
{
	if (object == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, object)) {
		return;
	}

	zend_class_entry *ce = phpgtk_ce_GObject;

	for (GType type = G_OBJECT_TYPE(object); type != 0; type = g_type_parent(type)) {
		const char *name = g_type_name(type);
		zend_class_entry *mapped = zend_hash_str_find_ptr(&phpgtk_gtypes, name, strlen(name));

		if (mapped != NULL) {
			ce = mapped;
			break;
		}
	}

	phpgtk_box_new(rv, ce, sink ? g_object_ref_sink(object) : g_object_ref(object), PHPGTK_GOBJECT);

	/* PHP can only connect a handler once the buffer is a PHP object: count its text changes from then on, so no handler runs before the counter. */
	if (GTK_IS_TEXT_BUFFER(object)) {
		phpgtk_buffer_generation(GTK_TEXT_BUFFER(object));
	}
}

void phpgtk_box_main_context(zval *rv, GMainContext *context)
{
	if (context == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, context)) {
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GMainContext, g_main_context_ref(context), PHPGTK_MAIN_CONTEXT);
}

/* Takes PHP's own reference, sinking a floating one (g_variant_new_*() returns floating references). */
void phpgtk_box_variant(zval *rv, GVariant *variant)
{
	if (variant == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, variant)) {
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GVariant, g_variant_ref_sink(variant), PHPGTK_VARIANT);
}

#define PHPGTK_GENERATION_KEY "phpgtk-text-generation"

static void phpgtk_generation_bump(guint *generation)
{
	(*generation)++;
}

static void phpgtk_generation_on_insert(GtkTextBuffer *buffer, GtkTextIter *location, gchar *text, gint len, gpointer generation)
{
	phpgtk_generation_bump(generation);
}

static void phpgtk_generation_on_delete(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end, gpointer generation)
{
	phpgtk_generation_bump(generation);
}

/* The buffer's text generation: bumped before and after every insert and delete, counting from the buffer's boxing. */
static guint *phpgtk_buffer_generation(GtkTextBuffer *buffer)
{
	guint *generation = g_object_get_data(G_OBJECT(buffer), PHPGTK_GENERATION_KEY);

	if (generation == NULL) {
		generation = g_new0(guint, 1);
		g_object_set_data_full(G_OBJECT(buffer), PHPGTK_GENERATION_KEY, generation, g_free);
		g_signal_connect(buffer, "insert-text", G_CALLBACK(phpgtk_generation_on_insert), generation);
		g_signal_connect(buffer, "delete-range", G_CALLBACK(phpgtk_generation_on_delete), generation);
		/* Both signals run last: bumping again after the default handler makes an iter taken inside a PHP handler stale once the change lands. */
		g_signal_connect_after(buffer, "insert-text", G_CALLBACK(phpgtk_generation_on_insert), generation);
		g_signal_connect_after(buffer, "delete-range", G_CALLBACK(phpgtk_generation_on_delete), generation);
	}

	return generation;
}

GtkTextIter *phpgtk_fresh_iter(zend_object *iter_obj)
{
	phpgtk_text_iter *box = PHPGTK_ITER_BOX(iter_obj);
	guint *generation = g_object_get_data(G_OBJECT(box->buffer), PHPGTK_GENERATION_KEY);

	if (!PHPGTK_PROBE_OFF("text-iter-stale") && (generation == NULL || *generation != box->generation)) {
		zend_throw_exception(phpgtk_ce_GtkException, "GtkTextIter is stale: its buffer's text changed since it was taken", 0); /* binding:text-iter-stale */
		return NULL;
	}

	return &box->iter;
}

/* A copy PHP owns, holding a reference on the iter's buffer: GTK's iters are stack values valid until the buffer's text changes. */
void phpgtk_box_text_iter(zval *rv, const GtkTextIter *iter)
{
	phpgtk_text_iter *box = g_new(phpgtk_text_iter, 1);

	box->iter = *iter;
	box->buffer = g_object_ref(gtk_text_iter_get_buffer(iter));
	box->generation = *phpgtk_buffer_generation(box->buffer);
	phpgtk_box_new(rv, phpgtk_ce_GtkTextIter, box, PHPGTK_TEXT_ITER);
}

/* Takes ownership of the reference handed in (g_date_time_new_*() and gtk_calendar_get_date() return new ones). */
void phpgtk_box_date_time(zval *rv, GDateTime *date_time)
{
	if (date_time == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, date_time)) {
		g_date_time_unref(date_time);
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GDateTime, date_time, PHPGTK_DATE_TIME);
}

/* Takes PHP's own reference (gtk_event_controller_get_current_event() and signal arguments are transfer none); scroll, button and touch events get their own class. */
void phpgtk_box_event(zval *rv, GdkEvent *event)
{
	if (event == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, event)) {
		return;
	}

	zend_class_entry *ce = phpgtk_ce_GdkEvent;

	switch (gdk_event_get_event_type(event)) {
		case GDK_SCROLL:
			ce = phpgtk_ce_GdkScrollEvent;
			break;
		case GDK_BUTTON_PRESS:
		case GDK_BUTTON_RELEASE:
			ce = phpgtk_ce_GdkButtonEvent;
			break;
		case GDK_TOUCH_BEGIN:
		case GDK_TOUCH_UPDATE:
		case GDK_TOUCH_END:
		case GDK_TOUCH_CANCEL:
			ce = phpgtk_ce_GdkTouchEvent;
			break;
		default:
			break;
	}

	phpgtk_box_new(rv, ce, gdk_event_ref(event), PHPGTK_EVENT);
}

#if GTK_CHECK_VERSION(4, 14, 0)
/* Takes PHP's own reference; the caller keeps whatever it held (gdk_display_get_dmabuf_formats() is transfer none). */
void phpgtk_box_dmabuf_formats(zval *rv, GdkDmabufFormats *formats)
{
	if (formats == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, formats)) {
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GdkDmabufFormats, gdk_dmabuf_formats_ref(formats), PHPGTK_DMABUF_FORMATS);
}
#endif

/* A (transfer full) return: PHP's reference replaces the one the call handed us. */
void phpgtk_box_gobject_full(zval *rv, gpointer object)
{
	phpgtk_box_gobject(rv, object);
	if (object != NULL) {
		g_object_unref(object);
	}
}

void phpgtk_box_variant_full(zval *rv, GVariant *variant)
{
	phpgtk_box_variant(rv, variant);
	if (variant != NULL) {
		g_variant_unref(variant);
	}
}

/* Takes ownership of the reference handed in (g_bytes_new() returns a new one). */
void phpgtk_box_bytes_full(zval *rv, GBytes *bytes)
{
	if (bytes == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, bytes)) {
		g_bytes_unref(bytes);
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GBytes, bytes, PHPGTK_BYTES);
}

/* Takes ownership of the copy handed in: a GdkFileList has no reference count. */
void phpgtk_box_file_list_full(zval *rv, GdkFileList *files)
{
	phpgtk_box_new(rv, phpgtk_ce_GdkFileList, files, PHPGTK_FILE_LIST);
}

/* Takes ownership of the reference handed in (cairo_region_create() returns a new one). */
void phpgtk_box_cairo_region_full(zval *rv, cairo_region_t *region)
{
	if (region == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, region)) {
		cairo_region_destroy(region);
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_CairoRegion, region, PHPGTK_CAIRO_REGION);
}

/* Takes ownership of the caller's reference. */
void phpgtk_box_scroll_info_full(zval *rv, GtkScrollInfo *info)
{
	if (info == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, info)) {
		gtk_scroll_info_unref(info);
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GtkScrollInfo, info, PHPGTK_SCROLL_INFO);
}

/* Takes PHP's own reference (gdk_clipboard_get_formats() is transfer none). */
void phpgtk_box_content_formats(zval *rv, GdkContentFormats *formats)
{
	if (formats == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, formats)) {
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GdkContentFormats, gdk_content_formats_ref(formats), PHPGTK_CONTENT_FORMATS);
}

void phpgtk_box_settings_schema_source(zval *rv, GSettingsSchemaSource *source)
{
	if (source == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, source)) {
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GSettingsSchemaSource, g_settings_schema_source_ref(source), PHPGTK_SETTINGS_SCHEMA_SOURCE);
}

void phpgtk_box_settings_schema_full(zval *rv, GSettingsSchema *schema)
{
	if (schema == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, schema)) {
		g_settings_schema_unref(schema);
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GSettingsSchema, schema, PHPGTK_SETTINGS_SCHEMA);
}

/* Takes PHP's own reference, sinking a floating one; the caller keeps whatever it held (a signal's GParamSpec is transfer none). */
void phpgtk_box_param_spec(zval *rv, GParamSpec *pspec)
{
	if (pspec == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	if (phpgtk_box_existing(rv, pspec)) {
		return;
	}

	phpgtk_box_new(rv, phpgtk_ce_GParamSpec, g_param_spec_ref_sink(pspec), PHPGTK_PARAM_SPEC);
}

void phpgtk_return_string(zval *rv, const char *str)
{
	if (str == NULL) {
		ZVAL_NULL(rv);
	} else {
		ZVAL_STRING(rv, str);
	}
}

/* g_action_parse_detailed_name() writes through every out-parameter, so each gets a real slot. */
bool phpgtk_is_detailed_action(const char *detailed)
{
	gchar *name = NULL;
	GVariant *target = NULL;
	GError *error = NULL;
	gboolean valid = g_action_parse_detailed_name(detailed, &name, &target, &error);

	g_free(name);
	if (target != NULL) {
		g_variant_unref(target);
	}
	if (error != NULL) {
		g_error_free(error);
	}

	return valid;
}

bool phpgtk_long_in_range(gint64 value, gint64 min, gint64 max, uint32_t arg_num)
{
	if (value < min || value > max) {
		zend_argument_value_error(arg_num, "must be between %" G_GINT64_FORMAT " and %" G_GINT64_FORMAT, min, max);
		return false;
	}

	return true;
}

bool phpgtk_guint_wide(const zval *zv)
{
#if SIZEOF_ZEND_LONG == 4
	if (Z_TYPE_P(zv) == IS_DOUBLE) {
		double d = Z_DVAL_P(zv);
		return d > ZEND_LONG_MAX && d <= G_MAXUINT && trunc(d) == d;
	}
#endif
	return false;
}

bool phpgtk_guint_arg(zval *arg, uint32_t arg_num, guint *dest)
{
	if (phpgtk_guint_wide(arg)) {
		*dest = (guint) Z_DVAL_P(arg);
		return true;
	}
	if (Z_TYPE_P(arg) == IS_DOUBLE) {
		double d = Z_DVAL_P(arg);
		if ((d < 0 || d > G_MAXUINT) && isfinite(d) && trunc(d) == d) {
			/* Report the range without narrowing an overflowing PHP literal. */
			return phpgtk_long_in_range(d < 0 ? -1 : (gint64) G_MAXUINT + 1, 0, G_MAXUINT, arg_num);
		}
	}
	zend_long number;
	if (!zend_parse_arg_long(arg, &number, NULL, false, arg_num)
			|| !phpgtk_long_in_range(number, 0, G_MAXUINT, arg_num)) {
		return false;
	}
	*dest = (guint) number;
	return true;
}

void phpgtk_guint_to_zval(zval *rv, guint number)
{
#if SIZEOF_ZEND_LONG == 4
	if (number > ZEND_LONG_MAX) {
		ZVAL_DOUBLE(rv, (double) number);
		return;
	}
#endif
	ZVAL_LONG(rv, (zend_long) number);
}

void phpgtk_int64_to_zval(zval *rv, gint64 number)
{
	if (number < ZEND_LONG_MIN || number > ZEND_LONG_MAX) {
		ZVAL_DOUBLE(rv, (double) number);
		return;
	}
	ZVAL_LONG(rv, (zend_long) number);
}

void phpgtk_uint64_to_zval(zval *rv, guint64 number)
{
#if SIZEOF_ZEND_LONG > 4
	ZVAL_LONG(rv, (zend_long) number);
#else
	if (number > (guint64) ZEND_LONG_MAX) {
		ZVAL_STR(rv, zend_strpprintf(0, "%" G_GUINT64_FORMAT, number));
		return;
	}
	ZVAL_LONG(rv, (zend_long) number);
#endif
}

gint64 phpgtk_int64_arg(const zval *number)
{
	double d;

	if (Z_TYPE_P(number) == IS_LONG) {
		return (gint64) Z_LVAL_P(number);
	}
	/* 2^63 is the first double past G_MAXINT64 and -2^63 is G_MININT64 exactly; a NaN fails both comparisons. */
	d = Z_DVAL_P(number);
	return d >= -9223372036854775808.0 && d < 9223372036854775808.0 ? (gint64) d : 0;
}

guint64 phpgtk_uint64_arg(const zend_string *str, zend_long lval)
{
	return str != NULL ? g_ascii_strtoull(ZSTR_VAL(str), NULL, 10) : (guint64) (gint64) lval;
}

zend_long phpgtk_enum_value(zend_object *obj_or_null, zend_long fallback)
{
	return obj_or_null != NULL ? Z_LVAL_P(zend_enum_fetch_case_value(obj_or_null)) : fallback;
}

/* A native enum value as the PHP enum case; a value the stub does not declare is an extension bug, reported as such. */
void phpgtk_return_enum(zval *rv, zend_class_entry *ce, zend_long value)
{
	zend_object *case_object = NULL;

	if (zend_enum_get_case_by_value(&case_object, ce, value, NULL, true) == FAILURE || case_object == NULL) {
		zend_throw_exception_ex(phpgtk_ce_GtkException, 0, "%s has no case for native value " ZEND_LONG_FMT, ZSTR_VAL(ce->name), value);
		ZVAL_NULL(rv);
		return;
	}

	ZVAL_OBJ_COPY(rv, case_object);
}

bool phpgtk_fd_from_zval(zval *zfd, uint32_t arg_num, int *fd)
{
	switch (Z_TYPE_P(zfd)) {
		case IS_LONG:
			/* An fd is an int: GLib judges a negative one. */
			if (Z_LVAL_P(zfd) < INT_MIN || Z_LVAL_P(zfd) > INT_MAX) {
				zend_argument_value_error(arg_num, "must be a valid file descriptor");
				return false;
			}
			*fd = (int) Z_LVAL_P(zfd);
			return true;

		case IS_RESOURCE: {
			php_stream *stream = (php_stream *) zend_fetch_resource2_ex(
				zfd, NULL, php_file_le_stream(), php_file_le_pstream()
			);
			php_socket_t stream_fd = -1;

			if (stream == NULL) {
				zend_argument_type_error(arg_num, "must be a valid stream resource");
				return false;
			}

			if (php_stream_cast(stream, PHP_STREAM_AS_FD_FOR_SELECT | PHP_STREAM_CAST_INTERNAL,
					(void **) &stream_fd, 0) != SUCCESS || stream_fd < 0) {
				zend_argument_value_error(arg_num, "must be a stream backed by a file descriptor");
				return false;
			}

			*fd = (int) stream_fd;
			return true;
		}

#ifdef PHPGTK_HAVE_SOCKETS
		case IS_OBJECT: {
			/* Resolved by name so gtk.so never links against ext/sockets symbols. */
			zend_class_entry *socket_class = zend_hash_str_find_ptr(CG(class_table), "socket", sizeof("socket") - 1);

			if (socket_class != NULL && Z_OBJCE_P(zfd) == socket_class) {
				php_socket *socket = Z_SOCKET_P(zfd);

				if (socket->bsd_socket < 0) {
					zend_argument_value_error(arg_num, "has already been closed");
					return false;
				}

				*fd = (int) socket->bsd_socket;
				return true;
			}
			break;
		}
#endif
	}

	zend_argument_type_error(arg_num, "must be of type Socket|resource|int, %s given", zend_zval_value_name(zfd));
	return false;
}

/* A signal parameter as PHP sees it: a GValue in a GValue as what it holds, objects, GdkEvents, GParamSpecs, GtkTextIters, GBytes and GdkFileLists boxed, enums and flags as ints, pointers and other boxed types as addresses. */
void phpgtk_gvalue_to_zval(zval *rv, const GValue *value)
{
	if (G_VALUE_HOLDS(value, GDK_TYPE_EVENT)) {
		phpgtk_box_event(rv, (GdkEvent *) g_value_peek_pointer(value));
		return;
	}

	switch (G_TYPE_FUNDAMENTAL(G_VALUE_TYPE(value))) {
		case G_TYPE_BOOLEAN: ZVAL_BOOL(rv, g_value_get_boolean(value)); return;
		case G_TYPE_CHAR:    ZVAL_LONG(rv, g_value_get_schar(value)); return;
		case G_TYPE_UCHAR:   ZVAL_LONG(rv, g_value_get_uchar(value)); return;
		case G_TYPE_INT:     ZVAL_LONG(rv, g_value_get_int(value)); return;
		case G_TYPE_UINT:    phpgtk_guint_to_zval(rv, g_value_get_uint(value)); return;
		case G_TYPE_LONG:    ZVAL_LONG(rv, g_value_get_long(value)); return;
		case G_TYPE_ULONG:   ZVAL_LONG(rv, (zend_long) g_value_get_ulong(value)); return;
		case G_TYPE_INT64:   phpgtk_int64_to_zval(rv, g_value_get_int64(value)); return;
		case G_TYPE_UINT64:  phpgtk_uint64_to_zval(rv, g_value_get_uint64(value)); return;
		case G_TYPE_FLOAT:   ZVAL_DOUBLE(rv, g_value_get_float(value)); return;
		case G_TYPE_DOUBLE:  ZVAL_DOUBLE(rv, g_value_get_double(value)); return;
		case G_TYPE_ENUM:    ZVAL_LONG(rv, g_value_get_enum(value)); return;
		case G_TYPE_FLAGS:   ZVAL_LONG(rv, (zend_long) g_value_get_flags(value)); return;
		case G_TYPE_POINTER: ZVAL_LONG(rv, (zend_long) (uintptr_t) g_value_get_pointer(value)); return;

		case G_TYPE_BOXED:
			if (G_VALUE_TYPE(value) == GTK_TYPE_TEXT_ITER && g_value_get_boxed(value) != NULL) {
				phpgtk_box_text_iter(rv, g_value_get_boxed(value));
			} else if (G_VALUE_TYPE(value) == G_TYPE_BYTES && g_value_get_boxed(value) != NULL) {
				phpgtk_box_bytes_full(rv, g_bytes_ref(g_value_get_boxed(value)));
			} else if (G_VALUE_TYPE(value) == GDK_TYPE_FILE_LIST && g_value_get_boxed(value) != NULL) {
				phpgtk_box_file_list_full(rv, g_value_dup_boxed(value));
			} else if (G_VALUE_TYPE(value) == G_TYPE_VALUE && g_value_get_boxed(value) != NULL) {
				phpgtk_gvalue_to_zval(rv, g_value_get_boxed(value));
			} else {
				ZVAL_LONG(rv, (zend_long) (uintptr_t) g_value_get_boxed(value));
			}
			return;

		case G_TYPE_STRING: {
			const char *str = g_value_get_string(value);
			if (str == NULL) {
				ZVAL_NULL(rv);
			} else {
				ZVAL_STRING(rv, str);
			}
			return;
		}

		case G_TYPE_OBJECT:
		case G_TYPE_INTERFACE:
			phpgtk_box_gobject(rv, g_value_get_object(value));
			return;

		case G_TYPE_VARIANT:
			phpgtk_box_variant(rv, g_value_get_variant(value));
			return;

		case G_TYPE_PARAM:
			phpgtk_box_param_spec(rv, g_value_get_param(value));
			return;
	}

	ZVAL_NULL(rv);
}

/* zv is an object of class ce (or null when nullable). */
static bool phpgtk_zval_is(zval *zv, zend_class_entry *ce)
{
	return Z_TYPE_P(zv) == IS_OBJECT && instanceof_function(Z_OBJCE_P(zv), ce);
}

/*
 * A PHP value into an already-typed GValue: handler returns, and emit / set_property parameters
 * once phpgtk_signal_param has checked them. Written only when the value is of the GType's own
 * kind (bool through zend_is_true, ints and floats by C conversion, an int-backed enum as its
 * value); otherwise the GValue keeps its default and false is returned.
 */
bool phpgtk_zval_to_gvalue(GValue *value, zval *zv)
{
	GType type = G_VALUE_TYPE(value);
	zend_long number;

	ZVAL_DEREF(zv);

	/* GdkEvent is its own fundamental type, an instance type GValue takes by g_value_set_instance(). */
	if (G_VALUE_HOLDS(value, GDK_TYPE_EVENT)) {
		if (Z_TYPE_P(zv) == IS_NULL) {
			g_value_set_instance(value, NULL);
			return true;
		}
		if (!phpgtk_zval_is(zv, phpgtk_ce_GdkEvent) || !g_type_is_a(G_TYPE_FROM_INSTANCE(PHPGTK_PTR(Z_OBJ_P(zv))), type)) {
			return false;
		}
		g_value_set_instance(value, PHPGTK_PTR(Z_OBJ_P(zv)));
		return true;
	}

	switch (G_TYPE_FUNDAMENTAL(type)) {
		case G_TYPE_BOOLEAN:
			g_value_set_boolean(value, zend_is_true(zv));
			return true;

		case G_TYPE_CHAR: case G_TYPE_UCHAR: case G_TYPE_INT: case G_TYPE_UINT: case G_TYPE_LONG:
		case G_TYPE_ULONG: case G_TYPE_INT64: case G_TYPE_UINT64: case G_TYPE_ENUM: case G_TYPE_FLAGS:
			if (Z_TYPE_P(zv) == IS_LONG) {
				number = Z_LVAL_P(zv);
			} else if (G_TYPE_FUNDAMENTAL(type) == G_TYPE_UINT && phpgtk_guint_wide(zv)) {
				g_value_set_uint(value, (guint) Z_DVAL_P(zv));
				return true;
			} else if (Z_TYPE_P(zv) == IS_DOUBLE && G_TYPE_FUNDAMENTAL(type) == G_TYPE_INT64) {
				/* Past what a 32-bit PHP int holds, a gint64 is a float and a guint64 its decimal digits */
				g_value_set_int64(value, phpgtk_int64_arg(zv));
				return true;
			} else if (Z_TYPE_P(zv) == IS_STRING && G_TYPE_FUNDAMENTAL(type) == G_TYPE_UINT64) {
				g_value_set_uint64(value, phpgtk_uint64_arg(Z_STR_P(zv), 0));
				return true;
			} else if (Z_TYPE_P(zv) == IS_OBJECT && (Z_OBJCE_P(zv)->ce_flags & ZEND_ACC_ENUM) && Z_OBJCE_P(zv)->enum_backing_type == IS_LONG) {
				number = Z_LVAL_P(zend_enum_fetch_case_value(Z_OBJ_P(zv)));
			} else {
				return false;
			}
			switch (G_TYPE_FUNDAMENTAL(type)) {
				case G_TYPE_CHAR:   g_value_set_schar(value, (gint8) number); break;
				case G_TYPE_UCHAR:  g_value_set_uchar(value, (guchar) number); break;
				case G_TYPE_INT:    g_value_set_int(value, (gint) number); break;
				case G_TYPE_UINT:   g_value_set_uint(value, (guint) number); break;
				case G_TYPE_LONG:   g_value_set_long(value, (glong) number); break;
				case G_TYPE_ULONG:  g_value_set_ulong(value, (gulong) number); break;
				case G_TYPE_INT64:  g_value_set_int64(value, (gint64) number); break;
				case G_TYPE_UINT64: g_value_set_uint64(value, (guint64) number); break;
				case G_TYPE_ENUM:   g_value_set_enum(value, (gint) number); break;
				default:            g_value_set_flags(value, (guint) number); break;
			}
			return true;

		case G_TYPE_FLOAT: case G_TYPE_DOUBLE:
			if (Z_TYPE_P(zv) != IS_LONG && Z_TYPE_P(zv) != IS_DOUBLE) {
				return false;
			}
			if (G_TYPE_FUNDAMENTAL(type) == G_TYPE_FLOAT) {
				g_value_set_float(value, (gfloat) zval_get_double(zv));
			} else {
				g_value_set_double(value, zval_get_double(zv));
			}
			return true;

		case G_TYPE_STRING:
			if (Z_TYPE_P(zv) == IS_NULL) {
				g_value_set_string(value, NULL);
				return true;
			}
			if (Z_TYPE_P(zv) != IS_STRING) {
				return false;
			}
			g_value_set_string(value, Z_STRVAL_P(zv));
			return true;

		case G_TYPE_OBJECT: case G_TYPE_INTERFACE:
			if (Z_TYPE_P(zv) == IS_NULL) {
				g_value_set_object(value, NULL);
				return true;
			}
			if (!phpgtk_zval_is(zv, phpgtk_ce_GObject) || !g_type_is_a(G_OBJECT_TYPE(PHPGTK_PTR(Z_OBJ_P(zv))), type)) {
				return false;
			}
			g_value_set_object(value, PHPGTK_PTR(Z_OBJ_P(zv)));
			return true;

		case G_TYPE_VARIANT:
			if (Z_TYPE_P(zv) == IS_NULL) {
				g_value_set_variant(value, NULL);
				return true;
			}
			if (!phpgtk_zval_is(zv, phpgtk_ce_GVariant)) {
				return false;
			}
			g_value_set_variant(value, PHPGTK_PTR(Z_OBJ_P(zv)));
			return true;

		case G_TYPE_PARAM:
			if (Z_TYPE_P(zv) == IS_NULL) {
				g_value_set_param(value, NULL);
				return true;
			}
			if (!phpgtk_zval_is(zv, phpgtk_ce_GParamSpec) || !g_type_is_a(G_PARAM_SPEC_TYPE(PHPGTK_PTR(Z_OBJ_P(zv))), type)) {
				return false;
			}
			g_value_set_param(value, PHPGTK_PTR(Z_OBJ_P(zv)));
			return true;

		case G_TYPE_POINTER:
			if (Z_TYPE_P(zv) != IS_LONG) {
				return false;
			}
			g_value_set_pointer(value, (gpointer) (uintptr_t) Z_LVAL_P(zv));
			return true;

		case G_TYPE_BOXED:
			if (Z_TYPE_P(zv) == IS_NULL) {
				g_value_set_boxed(value, NULL);
			} else if (Z_TYPE_P(zv) == IS_LONG) {
				g_value_set_boxed(value, (gconstpointer) (uintptr_t) Z_LVAL_P(zv)); /* an address: the pointer hand-off */
			} else if (type == GTK_TYPE_TEXT_ITER && phpgtk_zval_is(zv, phpgtk_ce_GtkTextIter)) {
				g_value_set_boxed(value, &PHPGTK_ITER_BOX(Z_OBJ_P(zv))->iter);
			} else if (type == G_TYPE_BYTES && phpgtk_zval_is(zv, phpgtk_ce_GBytes)) {
				g_value_set_boxed(value, PHPGTK_PTR(Z_OBJ_P(zv)));
			} else {
				return false;
			}
			return true;
	}

	return false;
}

/* A GError as a GError exception object, not thrown: message, code and domain filled. */
void phpgtk_gerror_object(zval *rv, const GError *error)
{
	const char *domain = g_quark_to_string(error->domain);

	object_init_ex(rv, phpgtk_ce_GError);
	zend_update_property_string(phpgtk_ce_GError, Z_OBJ_P(rv), "message", sizeof("message") - 1, error->message != NULL ? error->message : "");
	zend_update_property_long(phpgtk_ce_GError, Z_OBJ_P(rv), "code", sizeof("code") - 1, error->code);
	zend_update_property_string(phpgtk_ce_GError, Z_OBJ_P(rv), "domain", sizeof("domain") - 1, domain != NULL ? domain : "");
}

void phpgtk_throw_gerror(GError *error)
{
	zval exception;

	if (EG(exception) != NULL) {
		return;
	}

	phpgtk_gerror_object(&exception, error);
	zend_throw_exception_object(&exception);
}

bool phpgtk_on_main_thread(void)
{
#ifdef __APPLE__
	return pthread_main_np() != 0;
#else
	return (pid_t) syscall(SYS_gettid) == getpid();
#endif
}

#ifdef PHPGTK_PROBES
/* True when env PHPGTK_PROBE_OFF names this site id. */
bool phpgtk_probe_off(const char *id)
{
	const char *off = getenv("PHPGTK_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif

phpgtk_callout *phpgtk_callout_new(zval *callable)
{
	phpgtk_callout *callout = pecalloc(1, sizeof(phpgtk_callout), 1);

	ZVAL_COPY(&callout->callable, callable);
	callout->refcount = 1;
	callout->thread = pthread_self();

	callout->next = PHPGTK_G(callouts);
	if (callout->next != NULL) {
		callout->next->prev = callout;
	}
	PHPGTK_G(callouts) = callout;

	return callout;
}

static void phpgtk_callout_unlink(phpgtk_callout *callout)
{
	if (callout->prev != NULL) {
		callout->prev->next = callout->next;
	} else if (PHPGTK_G(callouts) == callout) {
		PHPGTK_G(callouts) = callout->next;
	}

	if (callout->next != NULL) {
		callout->next->prev = callout->prev;
	}

	callout->prev = callout->next = NULL;
}

void phpgtk_callout_retain(phpgtk_callout *callout)
{
	callout->refcount++;
}

bool phpgtk_callout_foreign(const phpgtk_callout *callout)
{
	if (!PHPGTK_PROBE_OFF("callout-owner-thread") && !pthread_equal(callout->thread, pthread_self())) {
		return true; /* binding:callout-owner-thread */
	}

	return false;
}

void phpgtk_callout_release(phpgtk_callout *callout)
{
	if (--callout->refcount > 0) {
		return;
	}

	if (!Z_ISUNDEF(callout->callable)) {
		/*
		 * The last native reference went away on another thread: the callable belongs to the
		 * owner thread's request, so the record stays linked, with nothing left to detach, for
		 * that thread's request end to free.
		 */
		if (phpgtk_callout_foreign(callout)) {
			callout->source_id = 0;
			callout->instance = NULL;
			return;
		}
		phpgtk_callout_unlink(callout);
		zval_ptr_dtor(&callout->callable);
		ZVAL_UNDEF(&callout->callable);
	}

	pefree(callout, 1);
}

/* Calls the PHP callable; false when it did not run (detached, or an exception already pending). */
bool phpgtk_callout_invoke(phpgtk_callout *callout, uint32_t argc, zval *argv, zval *retval)
{
	ZVAL_UNDEF(retval);

	if (Z_ISUNDEF(callout->callable) || EG(exception) != NULL) {
		return false;
	}

	zval callable;
	bool called;

	/* The callable may remove its own source or disconnect its own handler, so hold both. */
	phpgtk_callout_retain(callout);
	ZVAL_COPY(&callable, &callout->callable);

	called = call_user_function(NULL, NULL, &callable, retval, argc, argv) == SUCCESS && EG(exception) == NULL;

	zval_ptr_dtor(&callable);
	phpgtk_callout_release(callout);

	return called;
}

/*
 * At request end every source and handler still attached is removed and its
 * callable freed while the engine can still free it. GLib's destroy notify or
 * closure finalizer then frees the record.
 */
void phpgtk_callouts_detach_all(void)
{
	while (PHPGTK_G(callouts) != NULL) {
		phpgtk_callout *callout = PHPGTK_G(callouts);
		zval callable;

		ZVAL_COPY_VALUE(&callable, &callout->callable);
		ZVAL_UNDEF(&callout->callable);
		phpgtk_callout_unlink(callout);

		phpgtk_callout_retain(callout);
		if (callout->source_id != 0) {
			g_source_remove(callout->source_id);
		} else if (callout->instance != NULL && g_signal_handler_is_connected(callout->instance, callout->handler_id)) {
			g_signal_handler_disconnect(callout->instance, callout->handler_id);
		}
		phpgtk_callout_release(callout);

		zval_ptr_dtor(&callable);
	}
}
