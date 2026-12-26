#include "runtime.h"
#include "../stubs/GtkConstraint_arginfo.h"

static zend_class_entry *phpgtk_ce_GtkConstraintAttribute;
static zend_class_entry *phpgtk_ce_GtkConstraintRelation;
static zend_class_entry *phpgtk_ce_GtkConstraintStrength;
static zend_class_entry *phpgtk_ce_GtkCustomLayout;

void phpgtk_register_GtkConstraint(void)
{
	phpgtk_ce_GtkConstraintAttribute = register_class_GtkConstraintAttribute();
	phpgtk_ce_GtkConstraintRelation = register_class_GtkConstraintRelation();
	phpgtk_ce_GtkConstraintStrength = register_class_GtkConstraintStrength();

	phpgtk_ce_GtkLayoutManager = register_class_GtkLayoutManager(phpgtk_ce_GObject);
	phpgtk_object_setup(phpgtk_ce_GtkLayoutManager);
	phpgtk_map_gtype("GtkLayoutManager", phpgtk_ce_GtkLayoutManager);

	phpgtk_ce_GtkCustomLayout = register_class_GtkCustomLayout(phpgtk_ce_GtkLayoutManager);
	phpgtk_object_setup(phpgtk_ce_GtkCustomLayout);
	phpgtk_map_gtype("GtkCustomLayout", phpgtk_ce_GtkCustomLayout);

	phpgtk_ce_GtkConstraintLayout = register_class_GtkConstraintLayout(phpgtk_ce_GtkLayoutManager);
	phpgtk_object_setup(phpgtk_ce_GtkConstraintLayout);
	phpgtk_map_gtype("GtkConstraintLayout", phpgtk_ce_GtkConstraintLayout);

	phpgtk_ce_GtkConstraint = register_class_GtkConstraint(phpgtk_ce_GObject);
	phpgtk_object_setup(phpgtk_ce_GtkConstraint);
	phpgtk_map_gtype("GtkConstraint", phpgtk_ce_GtkConstraint);

	phpgtk_ce_GtkConstraintGuide = register_class_GtkConstraintGuide(phpgtk_ce_GObject, phpgtk_ce_GtkConstraintTarget);
	phpgtk_object_setup(phpgtk_ce_GtkConstraintGuide);
	phpgtk_map_gtype("GtkConstraintGuide", phpgtk_ce_GtkConstraintGuide);
}

#define THIS(cast) cast(PHPGTK_PTR(Z_OBJ_P(ZEND_THIS)))

/* ---- GtkLayoutManager -------------------------------------------------- */

ZEND_METHOD(GtkLayoutManager, layoutChanged)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	gtk_layout_manager_layout_changed(THIS(GTK_LAYOUT_MANAGER));
}

/* ---- GtkCustomLayout --------------------------------------------------- */

/* GTK hands the three functions the widget and no user data: each callable is held by the layout manager,
 * under its own name, and found again through the widget the layout manager is set on. */
static phpgtk_callout *phpgtk_custom_layout_callout(GtkWidget *widget, const char *name)
{
	return (phpgtk_callout *) g_object_get_data(G_OBJECT(gtk_widget_get_layout_manager(widget)), name);
}

/* The layout manager is finalized: GLib's reference to the callable goes. */
static void phpgtk_custom_layout_released(gpointer data)
{
	phpgtk_callout_release((phpgtk_callout *) data);
}

static GtkSizeRequestMode phpgtk_custom_layout_request_mode(GtkWidget *widget)
{
	phpgtk_callout *callout = phpgtk_custom_layout_callout(widget, "phpgtk-request-mode");
	GtkSizeRequestMode mode = GTK_SIZE_REQUEST_CONSTANT_SIZE;
	zval arg, retval;

	/* Asked on another thread: the callable is not entered there. */
	if (phpgtk_callout_foreign(callout)) {
		return mode;
	}

	phpgtk_box_gobject(&arg, widget);
	if (phpgtk_callout_invoke(callout, 1, &arg, &retval)
		&& Z_TYPE(retval) == IS_OBJECT
		&& instanceof_function(Z_OBJCE(retval), phpgtk_ce_GtkSizeRequestMode)) {
		mode = (GtkSizeRequestMode) phpgtk_enum_value(Z_OBJ(retval), GTK_SIZE_REQUEST_CONSTANT_SIZE);
	}
	zval_ptr_dtor(&arg);
	zval_ptr_dtor(&retval);

	return mode;
}

/* The four out-parameters go to PHP by reference, holding what GTK put in them, and come back the same way. */
static void phpgtk_custom_layout_measure(GtkWidget *widget, GtkOrientation orientation, int for_size,
	int *minimum, int *natural, int *minimum_baseline, int *natural_baseline)
{
	phpgtk_callout *callout = phpgtk_custom_layout_callout(widget, "phpgtk-measure");
	int *out[4] = {minimum, natural, minimum_baseline, natural_baseline};
	zval argv[7], retval;

	/* Asked on another thread: the callable is not entered there. */
	if (phpgtk_callout_foreign(callout)) {
		return;
	}

	phpgtk_box_gobject(&argv[0], widget);
	phpgtk_return_enum(&argv[1], phpgtk_ce_GtkOrientation, (zend_long) orientation);
	ZVAL_LONG(&argv[2], for_size);
	for (int i = 0; i < 4; i++) {
		ZVAL_LONG(&argv[3 + i], *out[i]);
		ZVAL_MAKE_REF(&argv[3 + i]);
	}
	if (phpgtk_callout_invoke(callout, 7, argv, &retval)) {
		for (int i = 0; i < 4; i++) {
			*out[i] = (int) zval_get_long(Z_REFVAL(argv[3 + i]));
		}
	}
	for (int i = 0; i < 7; i++) {
		zval_ptr_dtor(&argv[i]);
	}
	zval_ptr_dtor(&retval);
}

static void phpgtk_custom_layout_allocate(GtkWidget *widget, int width, int height, int baseline)
{
	phpgtk_callout *callout = phpgtk_custom_layout_callout(widget, "phpgtk-allocate");
	zval argv[4], retval;

	/* Asked on another thread: the callable is not entered there. */
	if (phpgtk_callout_foreign(callout)) {
		return;
	}

	phpgtk_box_gobject(&argv[0], widget);
	ZVAL_LONG(&argv[1], width);
	ZVAL_LONG(&argv[2], height);
	ZVAL_LONG(&argv[3], baseline);
	phpgtk_callout_invoke(callout, 4, argv, &retval);
	zval_ptr_dtor(&argv[0]);
	zval_ptr_dtor(&retval);
}

ZEND_METHOD(GtkCustomLayout, new)
{
	zval *request_mode, *measure, *allocate;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(request_mode)
		Z_PARAM_ZVAL(measure)
		Z_PARAM_ZVAL(allocate)
	ZEND_PARSE_PARAMETERS_END();
	PHPGTK_REQUIRE_MAIN_THREAD();

	bool asks = Z_TYPE_P(request_mode) != IS_NULL;
	if ((asks && !phpgtk_require_callable(request_mode, 1)) || !phpgtk_require_callable(measure, 2)
		|| !phpgtk_require_callable(allocate, 3)) {
		RETURN_THROWS();
	}

	GtkLayoutManager *layout = gtk_custom_layout_new(asks ? phpgtk_custom_layout_request_mode : NULL,
		phpgtk_custom_layout_measure, phpgtk_custom_layout_allocate);
	if (asks) {
		g_object_set_data_full(G_OBJECT(layout), "phpgtk-request-mode", phpgtk_callout_new(request_mode), phpgtk_custom_layout_released);
	}
	g_object_set_data_full(G_OBJECT(layout), "phpgtk-measure", phpgtk_callout_new(measure), phpgtk_custom_layout_released);
	g_object_set_data_full(G_OBJECT(layout), "phpgtk-allocate", phpgtk_callout_new(allocate), phpgtk_custom_layout_released);

	phpgtk_box_gobject_full(return_value, layout);
}

/* ---- GtkConstraintLayout ----------------------------------------------- */

ZEND_METHOD(GtkConstraintLayout, new)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	phpgtk_box_gobject_full(return_value, gtk_constraint_layout_new());
}

ZEND_METHOD(GtkConstraintLayout, addConstraint)
{
	zend_object *constraint;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(constraint, phpgtk_ce_GtkConstraint)
	ZEND_PARSE_PARAMETERS_END();
	PHPGTK_REQUIRE_MAIN_THREAD();

	/* gtk_constraint_layout_add_constraint() takes the caller's reference; the PHP object keeps its own. */
	gtk_constraint_layout_add_constraint(THIS(GTK_CONSTRAINT_LAYOUT), GTK_CONSTRAINT(g_object_ref(PHPGTK_PTR(constraint))));
}

ZEND_METHOD(GtkConstraintLayout, addGuide)
{
	zend_object *guide;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(guide, phpgtk_ce_GtkConstraintGuide)
	ZEND_PARSE_PARAMETERS_END();
	PHPGTK_REQUIRE_MAIN_THREAD();

	/* gtk_constraint_layout_add_guide() takes the caller's reference; the PHP object keeps its own. */
	gtk_constraint_layout_add_guide(THIS(GTK_CONSTRAINT_LAYOUT), GTK_CONSTRAINT_GUIDE(g_object_ref(PHPGTK_PTR(guide))));
}

/* ---- GtkConstraint ----------------------------------------------------- */

ZEND_METHOD(GtkConstraint, new)
{
	zend_object *target, *target_attribute, *relation, *source, *source_attribute;
	double multiplier, constant;
	zend_long strength;

	ZEND_PARSE_PARAMETERS_START(8, 8)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(target, phpgtk_ce_GtkConstraintTarget)
		Z_PARAM_OBJ_OF_CLASS(target_attribute, phpgtk_ce_GtkConstraintAttribute)
		Z_PARAM_OBJ_OF_CLASS(relation, phpgtk_ce_GtkConstraintRelation)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(source, phpgtk_ce_GtkConstraintTarget)
		Z_PARAM_OBJ_OF_CLASS(source_attribute, phpgtk_ce_GtkConstraintAttribute)
		Z_PARAM_DOUBLE(multiplier)
		Z_PARAM_DOUBLE(constant)
		Z_PARAM_LONG(strength)
	ZEND_PARSE_PARAMETERS_END();
	PHPGTK_REQUIRE_MAIN_THREAD();

	phpgtk_box_gobject_full(return_value, gtk_constraint_new(
		PHPGTK_OPTIONAL_PTR(target),
		(GtkConstraintAttribute) phpgtk_enum_value(target_attribute, 0),
		(GtkConstraintRelation) phpgtk_enum_value(relation, 0),
		PHPGTK_OPTIONAL_PTR(source),
		(GtkConstraintAttribute) phpgtk_enum_value(source_attribute, 0),
		multiplier, constant, (int) strength));
}

/* ---- GtkConstraintGuide ------------------------------------------------ */

ZEND_METHOD(GtkConstraintGuide, new)
{
	ZEND_PARSE_PARAMETERS_NONE();
	PHPGTK_REQUIRE_MAIN_THREAD();

	phpgtk_box_gobject_full(return_value, gtk_constraint_guide_new());
}

ZEND_METHOD(GtkConstraintGuide, setNatSize)
{
	zend_long width, height;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	gtk_constraint_guide_set_nat_size(THIS(GTK_CONSTRAINT_GUIDE), (int) width, (int) height);
}

ZEND_METHOD(GtkConstraintGuide, setMaxSize)
{
	zend_long width, height;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	gtk_constraint_guide_set_max_size(THIS(GTK_CONSTRAINT_GUIDE), (int) width, (int) height);
}
