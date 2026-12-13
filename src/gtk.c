/*
 * gtk: 1:1 bindings of GTK 4 and the GLib main loop GTK runs on. Functions
 * keep their C names; functions on a type are methods of the class named
 * after it.
 */

#include "runtime.h"
#include "ext/standard/info.h"
#include "ext/spl/spl_exceptions.h"
#include "../stubs/gtk_arginfo.h"

/* GIOCondition is backed by the host's poll(2) bits; the enum in the stub carries the POSIX values. */
_Static_assert(G_IO_IN == 1 && G_IO_PRI == 2 && G_IO_OUT == 4 && G_IO_ERR == 8 && G_IO_HUP == 16 && G_IO_NVAL == 32,
	"GIOCondition values differ from the stub's GIOCondition enum");

ZEND_DECLARE_MODULE_GLOBALS(gtk)

zend_class_entry *phpgtk_ce_GtkException;
zend_class_entry *phpgtk_ce_GError;
zend_class_entry *phpgtk_ce_GIOCondition;
zend_class_entry *phpgtk_ce_GObject;
zend_class_entry *phpgtk_ce_GApplication;
zend_class_entry *phpgtk_ce_GApplicationFlags;
zend_class_entry *phpgtk_ce_GtkApplication;
zend_class_entry *phpgtk_ce_GMainContext;
zend_class_entry *phpgtk_ce_GtkOrientation;
zend_class_entry *phpgtk_ce_GtkAlign;
zend_class_entry *phpgtk_ce_GtkWidget;
zend_class_entry *phpgtk_ce_GtkEventController;
zend_class_entry *phpgtk_ce_GtkEventControllerKey;
zend_class_entry *phpgtk_ce_GtkEventControllerMotion;
zend_class_entry *phpgtk_ce_GtkEventControllerScroll;
zend_class_entry *phpgtk_ce_GtkEventControllerFocus;
zend_class_entry *phpgtk_ce_GtkGesture;
zend_class_entry *phpgtk_ce_GtkGestureSingle;
zend_class_entry *phpgtk_ce_GtkGestureClick;
zend_class_entry *phpgtk_ce_GtkTextIter;
zend_class_entry *phpgtk_ce_GtkTextMark;
zend_class_entry *phpgtk_ce_GtkTextTag;
zend_class_entry *phpgtk_ce_GtkTextTagTable;
zend_class_entry *phpgtk_ce_GtkAdjustment;
zend_class_entry *phpgtk_ce_GtkGestureLongPress;
zend_class_entry *phpgtk_ce_GdkEvent;
zend_class_entry *phpgtk_ce_GdkScrollEvent;
zend_class_entry *phpgtk_ce_GdkButtonEvent;
zend_class_entry *phpgtk_ce_GdkTouchEvent;
zend_class_entry *phpgtk_ce_GtkEventControllerLegacy;
zend_class_entry *phpgtk_ce_GtkIMContext;
zend_class_entry *phpgtk_ce_GtkSettings;
zend_class_entry *phpgtk_ce_GtkIMMulticontext;
zend_class_entry *phpgtk_ce_GtkBox;
zend_class_entry *phpgtk_ce_GtkGrid;
zend_class_entry *phpgtk_ce_GtkFixed;
zend_class_entry *phpgtk_ce_GtkOverlay;
zend_class_entry *phpgtk_ce_GtkFlowBox;
zend_class_entry *phpgtk_ce_GtkFlowBoxChild;
zend_class_entry *phpgtk_ce_GtkConstraintTarget;
zend_class_entry *phpgtk_ce_GtkLayoutManager;
zend_class_entry *phpgtk_ce_GtkConstraintLayout;
zend_class_entry *phpgtk_ce_GtkConstraint;
zend_class_entry *phpgtk_ce_GtkConstraintGuide;
zend_class_entry *phpgtk_ce_GtkCssProvider;
zend_class_entry *phpgtk_ce_GdkDisplay;
zend_class_entry *phpgtk_ce_GdkSurface;
zend_class_entry *phpgtk_ce_GdkGLAPI;
zend_class_entry *phpgtk_ce_GdkGLContext;
zend_class_entry *phpgtk_ce_GtkGLArea;
zend_class_entry *phpgtk_ce_GdkMemoryFormat;
zend_class_entry *phpgtk_ce_GdkTexture;
zend_class_entry *phpgtk_ce_GdkMemoryTexture;
zend_class_entry *phpgtk_ce_GdkMemoryTextureBuilder;
zend_class_entry *phpgtk_ce_GdkDmabufTextureBuilder;
zend_class_entry *phpgtk_ce_GdkDmabufFormats;
zend_class_entry *phpgtk_ce_PangoEllipsizeMode;
zend_class_entry *phpgtk_ce_GtkJustification;
zend_class_entry *phpgtk_ce_GtkWrapMode;
zend_class_entry *phpgtk_ce_GtkLabel;
zend_class_entry *phpgtk_ce_GtkButton;
zend_class_entry *phpgtk_ce_GtkLinkButton;
zend_class_entry *phpgtk_ce_GCancellable;
zend_class_entry *phpgtk_ce_GAsyncResult;
zend_class_entry *phpgtk_ce_GtkUriLauncher;
zend_class_entry *phpgtk_ce_GFile;
zend_class_entry *phpgtk_ce_GListStore;
zend_class_entry *phpgtk_ce_GdkClipboard;
zend_class_entry *phpgtk_ce_GtkAlertDialog;
zend_class_entry *phpgtk_ce_GtkFileDialog;
zend_class_entry *phpgtk_ce_GtkFileLauncher;
zend_class_entry *phpgtk_ce_GdkContentFormats;
zend_class_entry *phpgtk_ce_PangoTabAlign;
zend_class_entry *phpgtk_ce_PangoLanguage;
zend_class_entry *phpgtk_ce_PangoFontDescription;
zend_class_entry *phpgtk_ce_PangoContext;
zend_class_entry *phpgtk_ce_PangoFontMetrics;
zend_class_entry *phpgtk_ce_PangoFont;
zend_class_entry *phpgtk_ce_PangoFontFace;
zend_class_entry *phpgtk_ce_PangoFontFamily;
zend_class_entry *phpgtk_ce_PangoTabArray;
zend_class_entry *phpgtk_ce_GSettingsSchemaSource;
zend_class_entry *phpgtk_ce_GSettingsSchema;
zend_class_entry *phpgtk_ce_GSettings;
zend_class_entry *phpgtk_ce_GtkFileFilter;
zend_class_entry *phpgtk_ce_GtkImage;
zend_class_entry *phpgtk_ce_GtkCheckButton;
zend_class_entry *phpgtk_ce_GtkSwitch;
zend_class_entry *phpgtk_ce_GtkToggleButton;
zend_class_entry *phpgtk_ce_GtkEntryBuffer;
zend_class_entry *phpgtk_ce_GtkEntryIconPosition;
zend_class_entry *phpgtk_ce_GtkEditable;
zend_class_entry *phpgtk_ce_GtkEntry;
zend_class_entry *phpgtk_ce_GtkTextBuffer;
zend_class_entry *phpgtk_ce_GtkTextView;
zend_class_entry *phpgtk_ce_GtkScale;
zend_class_entry *phpgtk_ce_GtkContentFit;
zend_class_entry *phpgtk_ce_GtkPolicyType;
zend_class_entry *phpgtk_ce_GtkRevealerTransitionType;
zend_class_entry *phpgtk_ce_GtkStringList;
zend_class_entry *phpgtk_ce_GtkStringObject;
zend_class_entry *phpgtk_ce_GtkDropDown;
zend_class_entry *phpgtk_ce_GtkCalendar;
zend_class_entry *phpgtk_ce_GtkProgressBar;
zend_class_entry *phpgtk_ce_GtkSpinner;
zend_class_entry *phpgtk_ce_GtkPicture;
zend_class_entry *phpgtk_ce_GtkSeparator;
zend_class_entry *phpgtk_ce_GtkScrolledWindow;
zend_class_entry *phpgtk_ce_GtkPaned;
zend_class_entry *phpgtk_ce_GtkNotebook;
zend_class_entry *phpgtk_ce_GtkRevealer;
zend_class_entry *phpgtk_ce_GtkSignalListItemFactory;
zend_class_entry *phpgtk_ce_GtkListItem;
zend_class_entry *phpgtk_ce_GtkColumnViewColumn;
zend_class_entry *phpgtk_ce_GtkColumnView;
zend_class_entry *phpgtk_ce_GtkSingleSelection;
zend_class_entry *phpgtk_ce_GtkTreeListModel;
zend_class_entry *phpgtk_ce_GtkTreeListRow;
zend_class_entry *phpgtk_ce_GtkTreeExpander;
zend_class_entry *phpgtk_ce_GtkScrollInfo;
zend_class_entry *phpgtk_ce_GtkMediaStream;
zend_class_entry *phpgtk_ce_GtkMediaFile;
zend_class_entry *phpgtk_ce_GtkVideo;
zend_class_entry *phpgtk_ce_GtkPopoverMenuBar;
zend_class_entry *phpgtk_ce_GtkPopover;
zend_class_entry *phpgtk_ce_GtkPositionType;
zend_class_entry *phpgtk_ce_GtkMenuButton;
zend_class_entry *phpgtk_ce_GtkScrollbar;
zend_class_entry *phpgtk_ce_GtkListView;
zend_class_entry *phpgtk_ce_GtkGridView;
zend_class_entry *phpgtk_ce_GtkHeaderBar;
zend_class_entry *phpgtk_ce_GtkPopoverMenu;
zend_class_entry *phpgtk_ce_GtkWindow;
zend_class_entry *phpgtk_ce_GtkApplicationWindow;
zend_class_entry *phpgtk_ce_GtkAboutDialog;
zend_class_entry *phpgtk_ce_GMenuModel;
zend_class_entry *phpgtk_ce_GMenu;
zend_class_entry *phpgtk_ce_GMenuItem;
zend_class_entry *phpgtk_ce_GSimpleAction;
zend_class_entry *phpgtk_ce_GSimpleActionGroup;
zend_class_entry *phpgtk_ce_GVariant;
zend_class_entry *phpgtk_ce_GDateTime;
zend_class_entry *phpgtk_ce_GParamSpec;
zend_class_entry *phpgtk_ce_GBytes;
zend_class_entry *phpgtk_ce_CairoRegion;
zend_class_entry *phpgtk_ce_GdkRectangle;
zend_class_entry *phpgtk_ce_GraphenePoint;
zend_class_entry *phpgtk_ce_GrapheneSize;
zend_class_entry *phpgtk_ce_GrapheneRect;
zend_class_entry *phpgtk_ce_GtkListItemFactory;
zend_class_entry *phpgtk_ce_GAction;
zend_class_entry *phpgtk_ce_GActionMap;
zend_class_entry *phpgtk_ce_GActionGroup;
zend_class_entry *phpgtk_ce_GListModel;
zend_class_entry *phpgtk_ce_GtkSelectionModel;
zend_class_entry *phpgtk_ce_GdkPaintable;
zend_class_entry *phpgtk_ce_GtkNative;
zend_class_entry *phpgtk_ce_GtkRoot;
zend_class_entry *phpgtk_ce_GtkStyleProvider;

/* ---- sources ---------------------------------------------------------- */

/* A source dispatched on another thread is dropped and kept: removing it there would free the callable off its thread. */
static gboolean phpgtk_source_func(gpointer data)
{
	zval retval;
	gboolean keep = G_SOURCE_REMOVE;

	if (phpgtk_callout_foreign((phpgtk_callout *) data)) {
		return G_SOURCE_CONTINUE;
	}
	if (phpgtk_callout_invoke((phpgtk_callout *) data, 0, NULL, &retval)) {
		keep = zend_is_true(&retval) ? G_SOURCE_CONTINUE : G_SOURCE_REMOVE;
	}
	zval_ptr_dtor(&retval);

	return keep;
}

static gboolean phpgtk_unix_fd_func(gint fd, GIOCondition condition, gpointer data)
{
	zval argv[2];
	zval retval;
	gboolean keep = G_SOURCE_REMOVE;

	if (phpgtk_callout_foreign((phpgtk_callout *) data)) {
		return G_SOURCE_CONTINUE;
	}
	ZVAL_LONG(&argv[0], fd);
	ZVAL_LONG(&argv[1], (zend_long) condition);

	if (phpgtk_callout_invoke((phpgtk_callout *) data, 2, argv, &retval)) {
		keep = zend_is_true(&retval) ? G_SOURCE_CONTINUE : G_SOURCE_REMOVE;
	}
	zval_ptr_dtor(&retval);

	return keep;
}

static void phpgtk_source_destroy(gpointer data)
{
	phpgtk_callout_release((phpgtk_callout *) data);
}

bool phpgtk_require_callable(zval *callable, uint32_t arg_num)
{
	if (!zend_is_callable(callable, 0, NULL)) {
		zend_argument_type_error(arg_num, "must be a valid callback");
		return false;
	}

	return true;
}

ZEND_FUNCTION(g_timeout_add)
{
	zend_long interval;
	zval *function;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(interval)
		Z_PARAM_ZVAL(function)
	ZEND_PARSE_PARAMETERS_END();

	if (interval < 0 || interval > G_MAXUINT) {
		zend_argument_value_error(1, "must be between 0 and %u", G_MAXUINT);
		RETURN_THROWS();
	}
	if (!phpgtk_require_callable(function, 2)) {
		RETURN_THROWS();
	}

	phpgtk_callout *callout = phpgtk_callout_new(function);
	callout->source_id = g_timeout_add_full(G_PRIORITY_DEFAULT, (guint) interval, phpgtk_source_func, callout, phpgtk_source_destroy);

	RETURN_LONG((zend_long) callout->source_id);
}

ZEND_FUNCTION(g_idle_add)
{
	zval *function;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(function)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpgtk_require_callable(function, 1)) {
		RETURN_THROWS();
	}

	phpgtk_callout *callout = phpgtk_callout_new(function);
	callout->source_id = g_idle_add_full(G_PRIORITY_DEFAULT_IDLE, phpgtk_source_func, callout, phpgtk_source_destroy);

	RETURN_LONG((zend_long) callout->source_id);
}

ZEND_FUNCTION(g_unix_fd_add)
{
	zend_long fd_long;
	zend_object *condition_case = NULL;
	zend_long condition_long = 0;
	zval *function;
	int fd;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(fd_long)
		Z_PARAM_OBJ_OF_CLASS_OR_LONG(condition_case, phpgtk_ce_GIOCondition, condition_long)
		Z_PARAM_ZVAL(function)
	ZEND_PARSE_PARAMETERS_END();

	/* The gint fd, through the existing fd conversion (its integer case). */
	zval fd_value;
	ZVAL_LONG(&fd_value, fd_long);
	zval *zfd = &fd_value;

	if (!phpgtk_fd_from_zval(zfd, 1, &fd) || !phpgtk_require_callable(function, 3)) {
		RETURN_THROWS();
	}

	phpgtk_callout *callout = phpgtk_callout_new(function);
	callout->source_id = g_unix_fd_add_full(G_PRIORITY_DEFAULT, fd,
		(GIOCondition) phpgtk_enum_value(condition_case, condition_long),
		phpgtk_unix_fd_func, callout, phpgtk_source_destroy);
	if (callout->source_id == 0) {
		/* GLib made no source, so it never calls the destroy notify: the callout goes here. */
		phpgtk_callout_release(callout);
		RETURN_LONG(0);
	}

	RETURN_LONG((zend_long) callout->source_id);
}

ZEND_FUNCTION(g_source_remove)
{
	zend_long tag;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(tag)
	ZEND_PARSE_PARAMETERS_END();

	/* A source id is a guint; GLib judges an id it does not know (a critical and false). */
	if (!phpgtk_long_in_range(tag, 0, (zend_long) G_MAXUINT, 1)) {
		RETURN_THROWS();
	}

	RETURN_BOOL(g_source_remove((guint) tag));
}

/* ---- signals ---------------------------------------------------------- */

static void phpgtk_closure_marshal(GClosure *closure, GValue *return_value, guint n_param_values,
	const GValue *param_values, gpointer invocation_hint, gpointer marshal_data)
{
	phpgtk_callout *callout = (phpgtk_callout *) closure->data;

	/* Emitted on another thread: dropped before anything is boxed, the return GValue left at its default. */
	if (phpgtk_callout_foreign(callout)) {
		return;
	}

	zval *argv = n_param_values > 0 ? safe_emalloc(n_param_values, sizeof(zval), 0) : NULL;
	zval retval;

	for (guint i = 0; i < n_param_values; i++) {
		phpgtk_gvalue_to_zval(&argv[i], &param_values[i]);
	}

	if (phpgtk_callout_invoke(callout, n_param_values, argv, &retval)
			&& return_value != NULL && G_VALUE_TYPE(return_value) != G_TYPE_INVALID) {
		phpgtk_zval_to_gvalue(return_value, &retval);
	}
	zval_ptr_dtor(&retval);

	for (guint i = 0; i < n_param_values; i++) {
		zval_ptr_dtor(&argv[i]);
	}
	if (argv != NULL) {
		efree(argv);
	}
}

static void phpgtk_closure_finalize(gpointer data, GClosure *closure)
{
	phpgtk_callout_release((phpgtk_callout *) data);
}

ZEND_FUNCTION(g_signal_connect)
{
	zend_object *instance;
	zend_string *detailed_signal;
	zval *handler;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJ_OF_CLASS(instance, phpgtk_ce_GObject)
		Z_PARAM_STR(detailed_signal)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();

	GObject *object = (GObject *) PHPGTK_PTR(instance);

	if (!phpgtk_require_callable(handler, 3)) {
		RETURN_THROWS();
	}

	phpgtk_callout *callout = phpgtk_callout_new(handler);
	GClosure *closure = g_closure_new_simple(sizeof(GClosure), callout);

	g_closure_set_marshal(closure, phpgtk_closure_marshal);
	g_closure_add_finalize_notifier(closure, callout, phpgtk_closure_finalize);

	callout->instance = object;
	/* GLib parses the name: a signal the type does not have is a critical and 0. */
	callout->handler_id = g_signal_connect_closure(object, ZSTR_VAL(detailed_signal), closure, FALSE);
	if (callout->handler_id == 0) {
		/* GLib never took the floating closure: sinking it finalizes it, which releases the callout. */
		g_closure_sink(closure);
		RETURN_LONG(0);
	}

	RETURN_LONG((zend_long) callout->handler_id);
}

/* A PHP int checked against the C type of a parameter or property before it is converted (the conversion would truncate it). */
static bool phpgtk_long_fits(GType type, zend_long value, uint32_t arg_num, const char *subject)
{
	gint64 min = G_MININT64;
	guint64 max = G_MAXINT64;

	switch (G_TYPE_FUNDAMENTAL(type)) {
		case G_TYPE_CHAR: min = G_MININT8; max = G_MAXINT8; break;
		case G_TYPE_UCHAR: min = 0; max = G_MAXUINT8; break;
		case G_TYPE_INT: case G_TYPE_ENUM: min = G_MININT; max = G_MAXINT; break;
		case G_TYPE_UINT: case G_TYPE_FLAGS: min = 0; max = G_MAXUINT; break;
		case G_TYPE_ULONG: case G_TYPE_UINT64: min = 0; break;
		default: return true;
	}

	if (value < min || (value > 0 && (guint64) value > max)) {
		zend_argument_value_error(arg_num, "does not fit the %s of %s", g_type_name(type), subject);
		return false;
	}

	return true;
}

/* One PHP value into a signal parameter of type $type, checked against the type first. */
static bool phpgtk_signal_param(GValue *value, GType type, zval *param, uint32_t arg_num, const char *subject, const char *caller)
{
	ZVAL_DEREF(param);

	switch (G_TYPE_FUNDAMENTAL(type)) {
		case G_TYPE_BOOLEAN:
			if (Z_TYPE_P(param) != IS_TRUE && Z_TYPE_P(param) != IS_FALSE) {
				zend_argument_type_error(arg_num, "must be of type bool for %s, %s given", subject, zend_zval_value_name(param));
				return false;
			}
			break;

		case G_TYPE_CHAR: case G_TYPE_UCHAR: case G_TYPE_INT: case G_TYPE_UINT: case G_TYPE_LONG:
		case G_TYPE_ULONG: case G_TYPE_INT64: case G_TYPE_UINT64: case G_TYPE_ENUM: case G_TYPE_FLAGS:
			/* Only an int-backed enum has a case value to fetch; a pure enum has no value slot. */
			if (Z_TYPE_P(param) == IS_OBJECT && (Z_OBJCE_P(param)->ce_flags & ZEND_ACC_ENUM)
					&& Z_OBJCE_P(param)->enum_backing_type == IS_LONG) {
				zend_long case_value = Z_LVAL_P(zend_enum_fetch_case_value(Z_OBJ_P(param)));
				if (!phpgtk_long_fits(type, case_value, arg_num, subject)) {
					return false;
				}
				g_value_init(value, type);
				zval as_long;
				ZVAL_LONG(&as_long, case_value);
				phpgtk_zval_to_gvalue(value, &as_long);
				return true;
			}
			if (Z_TYPE_P(param) != IS_LONG) {
				zend_argument_type_error(arg_num, "must be of type int for %s, %s given", subject, zend_zval_value_name(param));
				return false;
			}
			if (!phpgtk_long_fits(type, Z_LVAL_P(param), arg_num, subject)) {
				return false;
			}
			break;

		case G_TYPE_FLOAT: case G_TYPE_DOUBLE:
			if (Z_TYPE_P(param) != IS_LONG && Z_TYPE_P(param) != IS_DOUBLE) {
				zend_argument_type_error(arg_num, "must be of type float for %s, %s given", subject, zend_zval_value_name(param));
				return false;
			}
			break;

		case G_TYPE_STRING:
			if (Z_TYPE_P(param) != IS_STRING && Z_TYPE_P(param) != IS_NULL) {
				zend_argument_type_error(arg_num, "must be of type ?string for %s, %s given", subject, zend_zval_value_name(param));
				return false;
			}
			break;

		case G_TYPE_OBJECT:
		case G_TYPE_INTERFACE:
			g_value_init(value, type);
			if (Z_TYPE_P(param) == IS_NULL) {
				return true;
			}
			if (Z_TYPE_P(param) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(param), phpgtk_ce_GObject)
					|| !g_type_is_a(G_OBJECT_TYPE(PHPGTK_PTR(Z_OBJ_P(param))), type)) {
				g_value_unset(value);
				zend_argument_type_error(arg_num, "must be a %s or null for %s, %s given", g_type_name(type), subject, zend_zval_value_name(param));
				return false;
			}
			g_value_set_object(value, PHPGTK_PTR(Z_OBJ_P(param)));
			return true;

		default:
			/* Variants, param specs, pointers and boxed types: phpgtk_zval_to_gvalue says whether the value is of their kind. */
			break;
	}

	g_value_init(value, type);
	if (!phpgtk_zval_to_gvalue(value, param)) {
		g_value_unset(value);
		zend_argument_type_error(arg_num, "must be a %s value for %s in %s, %s given", g_type_name(type), subject, caller, zend_zval_value_name(param));
		return false;
	}
	return true;
}

ZEND_FUNCTION(g_signal_emit_by_name)
{
	zend_object *instance;
	zend_string *detailed_signal;
	zval *params = NULL;
	uint32_t param_count = 0;
	guint signal_id;
	GQuark detail;
	GSignalQuery query;

	ZEND_PARSE_PARAMETERS_START(2, -1)
		Z_PARAM_OBJ_OF_CLASS(instance, phpgtk_ce_GObject)
		Z_PARAM_STR(detailed_signal)
		Z_PARAM_VARIADIC('*', params, param_count)
	ZEND_PARSE_PARAMETERS_END();

	GObject *object = (GObject *) PHPGTK_PTR(instance);

	if (!g_signal_parse_name(ZSTR_VAL(detailed_signal), G_OBJECT_TYPE(object), &signal_id, &detail, TRUE)) {
		/* GLib parses the name before it reads any parameter: a signal the type does not have is its critical. */
		g_signal_emit_by_name(object, ZSTR_VAL(detailed_signal));
		RETURN_NULL();
	}

	g_signal_query(signal_id, &query);
	if (param_count != query.n_params) {
		zend_argument_count_error("g_signal_emit_by_name(): %s takes %u parameters, %u given",
			ZSTR_VAL(detailed_signal), query.n_params, param_count);
		RETURN_THROWS();
	}

	char signal_subject[160];
	g_snprintf(signal_subject, sizeof(signal_subject), "signal %s", ZSTR_VAL(detailed_signal));

	GValue *values = ecalloc(param_count + 1, sizeof(GValue));
	g_value_init(&values[0], G_OBJECT_TYPE(object));
	g_value_set_object(&values[0], object);

	uint32_t filled = 0;
	for (; filled < param_count; filled++) {
		GType type = query.param_types[filled] & ~G_SIGNAL_TYPE_STATIC_SCOPE;
		if (!phpgtk_signal_param(&values[filled + 1], type, &params[filled], filled + 3, signal_subject, "g_signal_emit_by_name()")) {
			break;
		}
	}

	if (filled == param_count) {
		GType return_type = query.return_type & ~G_SIGNAL_TYPE_STATIC_SCOPE;
		GValue result = G_VALUE_INIT;

		if (return_type != G_TYPE_NONE) {
			g_value_init(&result, return_type);
		}
		g_signal_emitv(values, signal_id, detail, return_type != G_TYPE_NONE ? &result : NULL);
		if (return_type != G_TYPE_NONE) {
			phpgtk_gvalue_to_zval(return_value, &result);
			g_value_unset(&result);
		}
	}

	for (uint32_t i = 0; i <= filled && i <= param_count; i++) {
		if (G_IS_VALUE(&values[i])) {
			g_value_unset(&values[i]);
		}
	}
	efree(values);

	if (filled != param_count) {
		RETURN_THROWS();
	}
}

ZEND_FUNCTION(g_signal_handler_disconnect)
{
	zend_object *instance;
	zend_long handler_id;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(instance, phpgtk_ce_GObject)
		Z_PARAM_LONG(handler_id)
	ZEND_PARSE_PARAMETERS_END();

	g_signal_handler_disconnect(PHPGTK_PTR(instance), (gulong) handler_id);
}

ZEND_FUNCTION(g_signal_handler_is_connected)
{
	zend_object *instance;
	zend_long handler_id;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(instance, phpgtk_ce_GObject)
		Z_PARAM_LONG(handler_id)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(g_signal_handler_is_connected(PHPGTK_PTR(instance), (gulong) handler_id));
}

ZEND_FUNCTION(g_object_get_property)
{
	zend_object *instance;
	zend_string *property;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(instance, phpgtk_ce_GObject)
		Z_PARAM_STR(property)
	ZEND_PARSE_PARAMETERS_END();
	PHPGTK_REQUIRE_MAIN_THREAD();

	/* An uninitialised GValue takes the property's type; for a property GLib does not know, it warns and leaves the value unset (null). */
	GValue value = G_VALUE_INIT;
	g_object_get_property(G_OBJECT(PHPGTK_PTR(instance)), ZSTR_VAL(property), &value);
	if (!G_IS_VALUE(&value)) {
		RETURN_NULL();
	}
	phpgtk_gvalue_to_zval(return_value, &value);
	g_value_unset(&value);
}

ZEND_FUNCTION(g_object_set_property)
{
	zend_object *instance;
	zend_string *property;
	zval *value;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJ_OF_CLASS(instance, phpgtk_ce_GObject)
		Z_PARAM_STR(property)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	PHPGTK_REQUIRE_MAIN_THREAD();

	GObject *object = G_OBJECT(PHPGTK_PTR(instance));
	GParamSpec *spec = g_object_class_find_property(G_OBJECT_GET_CLASS(object), ZSTR_VAL(property));
	GValue gvalue = G_VALUE_INIT;

	/*
	 * The value is converted to the property's type. GLib judges the rest and warns: a property it
	 * does not know (named with no value, which GLib does not read then), one that is not writable,
	 * and a value invalid or out of range for it.
	 */
	if (spec != NULL) {
		GType value_type = G_PARAM_SPEC_VALUE_TYPE(spec);
		char subject[160];
		g_snprintf(subject, sizeof(subject), "property %s", ZSTR_VAL(property));
		if (!phpgtk_signal_param(&gvalue, value_type, value, 3, subject, "g_object_set_property()")) {
			RETURN_THROWS();
		}
	}
	g_object_set_property(object, ZSTR_VAL(property), &gvalue);
	if (G_IS_VALUE(&gvalue)) {
		g_value_unset(&gvalue);
	}
}

/*
 * n_properties is the count of $names. Each value is converted to its property's type as
 * g_object_set_property() converts it; a name GLib does not know, or one with no value at its
 * index, goes in with an empty GValue, which GLib answers with a warning.
 */
ZEND_FUNCTION(g_object_new_with_properties)
{
	zend_string *type_name;
	HashTable *names_ht;
	HashTable *values_ht;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(type_name)
		Z_PARAM_ARRAY_HT(names_ht)
		Z_PARAM_ARRAY_HT(values_ht)
	ZEND_PARSE_PARAMETERS_END();
	PHPGTK_REQUIRE_MAIN_THREAD();

	const char **names = phpgtk_string_array(names_ht, 2);
	if (names == NULL) {
		RETURN_THROWS();
	}
	guint count = zend_hash_num_elements(names_ht);
	GType type = g_type_from_name(ZSTR_VAL(type_name));
	GObjectClass *klass = G_TYPE_IS_OBJECT(type) ? g_type_class_ref(type) : NULL;
	GValue *values = ecalloc(count + 1, sizeof(GValue));
	bool ok = true;

	for (guint i = 0; i < count; i++) {
		zval *value = zend_hash_index_find(values_ht, i);
		GParamSpec *spec = klass != NULL ? g_object_class_find_property(klass, names[i]) : NULL;
		if (value == NULL || spec == NULL) {
			continue;
		}
		char subject[160];
		g_snprintf(subject, sizeof(subject), "property %s", names[i]);
		if (!phpgtk_signal_param(&values[i], G_PARAM_SPEC_VALUE_TYPE(spec), value, 3, subject, "g_object_new_with_properties()")) {
			ok = false;
			break;
		}
	}

	if (ok) {
		GObject *object = g_object_new_with_properties(type, count, names, values);
		if (object == NULL) {
			RETVAL_NULL();
		} else {
			/* A floating reference (GInitiallyUnowned) is sunk, so the box owns the one reference either way. */
			if (g_object_is_floating(object)) {
				g_object_ref_sink(object);
			}
			phpgtk_box_gobject_full(return_value, object);
		}
	}

	for (guint i = 0; i < count; i++) {
		if (G_IS_VALUE(&values[i])) {
			g_value_unset(&values[i]);
		}
	}
	efree(values);
	efree(names);
	if (klass != NULL) {
		g_type_class_unref(klass);
	}
}

/* ---- GTK -------------------------------------------------------------- */

ZEND_FUNCTION(gtk_init)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	gtk_init();
}

ZEND_FUNCTION(gtk_init_check)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	RETURN_BOOL(gtk_init_check());
}

ZEND_FUNCTION(gtk_is_initialized)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(gtk_is_initialized());
}

ZEND_FUNCTION(gtk_get_major_version)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(gtk_get_major_version());
}

ZEND_FUNCTION(gtk_get_minor_version)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(gtk_get_minor_version());
}

ZEND_FUNCTION(gtk_get_micro_version)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(gtk_get_micro_version());
}

ZEND_FUNCTION(g_set_prgname)
{
	zend_string *prgname;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(prgname)
	ZEND_PARSE_PARAMETERS_END();

	g_set_prgname(ZSTR_VAL(prgname));
}

ZEND_FUNCTION(g_get_prgname)
{
	ZEND_PARSE_PARAMETERS_NONE();

	const char *prgname = g_get_prgname();
	if (prgname == NULL) {
		RETURN_NULL();
	}
	RETURN_STRING(prgname);
}

/* ---- module ----------------------------------------------------------- */

static PHP_GINIT_FUNCTION(gtk)
{
#if defined(COMPILE_DL_GTK) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	zend_hash_init(&gtk_globals->boxes, 32, NULL, NULL, 1);
	gtk_globals->callouts = NULL;
}

static PHP_GSHUTDOWN_FUNCTION(gtk)
{
	zend_hash_destroy(&gtk_globals->boxes);
}

PHP_MINIT_FUNCTION(gtk)
{
	register_gtk_symbols(module_number);
#ifdef PHPGTK_PROBES
	/* Only a probe build has it: tests/Probes skips without it. */
	REGISTER_BOOL_CONSTANT("PHPGTK_PROBES", true, CONST_PERSISTENT);
#endif

	phpgtk_ce_GIOCondition = register_class_GIOCondition();
	phpgtk_ce_GtkException = register_class_GtkException(spl_ce_RuntimeException);
	phpgtk_ce_GError = register_class_GError(spl_ce_RuntimeException);

	phpgtk_register_GObject();
	/* GActionMap, GActionGroup and GListModel come first: the GApplication and widget classes implement them. */
	phpgtk_register_GAction();
	phpgtk_register_GApplication();
	phpgtk_register_GtkApplication();
	phpgtk_register_GMainContext();
	phpgtk_register_GVariant();
	phpgtk_register_GDateTime();
	phpgtk_register_GtkCss();
	phpgtk_register_GdkSurface();
	phpgtk_register_GdkTexture();
	phpgtk_register_GtkWidget();
	phpgtk_register_GtkConstraint();
	phpgtk_register_GtkEventController();
	phpgtk_register_GtkText();
	phpgtk_register_GtkControls();
	phpgtk_register_GdkGLContext();
	phpgtk_register_GtkGLArea();
	phpgtk_register_GtkColumnView();
	phpgtk_register_GtkVideo();
	phpgtk_register_GtkWindow();
	phpgtk_register_GtkUriLauncher();
	phpgtk_register_GtkDialogs();
	phpgtk_register_GMenu();
	phpgtk_register_Pango(module_number);
	phpgtk_register_GSettings();

	return SUCCESS;
}

PHP_RINIT_FUNCTION(gtk)
{
#if defined(COMPILE_DL_GTK) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

PHP_RSHUTDOWN_FUNCTION(gtk)
{
	phpgtk_callouts_detach_all();
	return SUCCESS;
}

PHP_MINFO_FUNCTION(gtk)
{
	char gtk_version[32];
	char glib_version[32];

	snprintf(gtk_version, sizeof(gtk_version), "%u.%u.%u (built %d.%d.%d)",
		gtk_get_major_version(), gtk_get_minor_version(), gtk_get_micro_version(),
		GTK_MAJOR_VERSION, GTK_MINOR_VERSION, GTK_MICRO_VERSION);
	snprintf(glib_version, sizeof(glib_version), "%u.%u.%u (built %d.%d.%d)",
		glib_major_version, glib_minor_version, glib_micro_version,
		GLIB_MAJOR_VERSION, GLIB_MINOR_VERSION, GLIB_MICRO_VERSION);

	php_info_print_table_start();
	php_info_print_table_row(2, "gtk support", "enabled");
	php_info_print_table_row(2, "Version", PHP_GTK_VERSION);
	php_info_print_table_row(2, "GTK", gtk_version);
	php_info_print_table_row(2, "GLib", glib_version);
	php_info_print_table_end();
}

zend_module_entry gtk_module_entry = {
	STANDARD_MODULE_HEADER,
	"gtk",
	ext_functions,
	PHP_MINIT(gtk),
	NULL,
	PHP_RINIT(gtk),
	PHP_RSHUTDOWN(gtk),
	PHP_MINFO(gtk),
	PHP_GTK_VERSION,
	PHP_MODULE_GLOBALS(gtk),
	PHP_GINIT(gtk),
	PHP_GSHUTDOWN(gtk),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_GTK
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(gtk)
#endif
