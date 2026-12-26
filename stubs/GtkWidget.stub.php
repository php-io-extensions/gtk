<?php

/** @generate-class-entries */

enum GtkPositionType: int
{
    case LEFT = 0;
    case RIGHT = 1;
    case TOP = 2;
    case BOTTOM = 3;
}

enum GtkOrientation: int
{
    case HORIZONTAL = 0;
    case VERTICAL = 1;
}

enum GtkAlign: int
{
    case FILL = 0;
    case START = 1;
    case END = 2;
    case CENTER = 3;
    case BASELINE_FILL = 4;
    case BASELINE_CENTER = 5;
}

enum GtkDirectionType: int
{
    case TAB_FORWARD = 0;
    case TAB_BACKWARD = 1;
    case UP = 2;
    case DOWN = 3;
    case LEFT = 4;
    case RIGHT = 5;
}

enum GtkOverflow: int
{
    case VISIBLE = 0;
    case HIDDEN = 1;
}

enum GtkSizeRequestMode: int
{
    case HEIGHT_FOR_WIDTH = 0;
    case WIDTH_FOR_HEIGHT = 1;
    case CONSTANT_SIZE = 2;
}

enum GtkSelectionMode: int
{
    case NONE = 0;
    case SINGLE = 1;
    case BROWSE = 2;
    case MULTIPLE = 3;
}

/** graphene_point_t: a point, x and y. */
final class GraphenePoint
{
    public float $x;

    public float $y;

    public function __construct(float $x, float $y) {}
}

/** graphene_size_t: a size, width and height. */
final class GrapheneSize
{
    public float $width;

    public float $height;

    public function __construct(float $width, float $height) {}
}

/** graphene_rect_t: a rectangle, its origin and its size. */
final class GrapheneRect
{
    public GraphenePoint $origin;

    public GrapheneSize $size;

    public function __construct(GraphenePoint $origin, GrapheneSize $size) {}
}

/** GtkConstraintTarget: what a GtkConstraint can bind, implemented by GtkWidget and GtkConstraintGuide. */
interface GtkConstraintTarget
{
}

/**
 * @not-serializable
 */
class GtkWidget extends GObject implements GtkConstraintTarget
{
    public function show(): void {}

    public function hide(): void {}

    public function getVisible(): bool {}

    public function getRealized(): bool {}

    public function getMapped(): bool {}

    public function setVisible(bool $visible): void {}

    public function getOpacity(): float {}

    /** GTK clamps $opacity to 0.0..1.0; CSS opacity on the widget multiplies with it. */
    public function setOpacity(float $opacity): void {}

    /** gtk_widget_set_cursor_from_name(): a CSS cursor name; null unsets the widget's cursor. */
    public function setCursorFromName(?string $name): void {}

    /** gtk_widget_set_tooltip_text(): null unsets the tooltip. */
    public function setTooltipText(?string $text): void {}

    public function getTooltipText(): ?string {}

    /** gtk_widget_get_layout_manager(): the widget's layout manager, null when it has none. */
    public function getLayoutManager(): ?GtkLayoutManager {}

    /** gtk_widget_set_layout_manager(): the widget takes its own reference; null removes it. */
    public function setLayoutManager(?GtkLayoutManager $layoutManager): void {}

    public function getOverflow(): GtkOverflow {}

    public function setOverflow(GtkOverflow $overflow): void {}

    public function getCanTarget(): bool {}

    public function setCanTarget(bool $canTarget): void {}

    public function getHexpand(): bool {}

    public function setHexpand(bool $expand): void {}

    public function getVexpand(): bool {}

    public function setVexpand(bool $expand): void {}

    public function getParent(): ?GtkWidget {}

    /** $group null removes the prefix. */
    public function insertActionGroup(string $name, ?GActionGroup $group): void {}

    public function activateActionVariant(string $name, ?GVariant $args): bool {}

    /** gtk_widget_activate(): false when the widget is not activatable */
    public function activate(): bool {}

    public function getHalign(): GtkAlign {}

    public function setHalign(GtkAlign $align): void {}

    public function getValign(): GtkAlign {}

    public function setValign(GtkAlign $align): void {}

    public function setSizeRequest(int $width, int $height): void {}

    /** @return array{int, int} [width, height]; -1 = unset */
    public function getSizeRequest(): array {}

    public function getWidth(): int {}

    /** Device pixels per application pixel on the widget's surface: 2 on a HiDPI display. */
    public function getScaleFactor(): int {}

    public function getHeight(): int {}

    public function getSensitive(): bool {}

    public function setSensitive(bool $sensitive): void {}

    /**
     * gtk_widget_get_color(): the foreground colour CSS computed for this widget's node.
     *
     * @return array{float, float, float, float} [red, green, blue, alpha], 0..1
     */
    public function getColor(): array {}

    /** gtk_widget_is_sensitive(): sensitive itself and every ancestor sensitive too */
    public function isSensitive(): bool {}

    /** gtk_widget_grab_focus(): false when the widget cannot take focus. */
    public function grabFocus(): bool {}

    /** gtk_widget_child_focus(): false when focus left the widget or nothing inside it took focus. */
    public function childFocus(GtkDirectionType $direction): bool {}

    public function hasFocus(): bool {}

    public function setMarginStart(int $margin): void {}

    public function setMarginEnd(int $margin): void {}

    public function setMarginTop(int $margin): void {}

    public function setMarginBottom(int $margin): void {}

    public function addCssClass(string $cssClass): void {}

    public function removeCssClass(string $cssClass): void {}

    /** gtk_widget_add_controller(): the widget holds the controller until removeController() or its own end. */
    public function addController(GtkEventController $controller): void {}

    public function removeController(GtkEventController $controller): void {}

    /**
     * gtk_widget_compute_point(): $point in this widget's coordinates, written to $outPoint in $target's.
     * False when the widgets share no common ancestor.
     */
    public function computePoint(GtkWidget $target, GraphenePoint $point, ?GraphenePoint &$outPoint): bool {}

    /** gtk_widget_pick(): the innermost descendant at ($x, $y) in this widget's coordinates; $flags GTK_PICK_* ORed. */
    public function pick(float $x, float $y, int $flags): ?GtkWidget {}

    public function hasCssClass(string $cssClass): bool {}

    /** @return array{minimum: int, natural: int, minimumBaseline: int, naturalBaseline: int} */
    public function measure(GtkOrientation $orientation, int $forSize): array {}

    public function getRequestMode(): GtkSizeRequestMode {}

    /** gtk_widget_size_allocate(): places a child in its parent's coordinates, for a parent's own layout to call; $baseline -1 = none. */
    public function sizeAllocate(GdkRectangle $allocation, int $baseline): void {}

    /** gtk_widget_get_native(): the GtkNative ancestor (a window or popover), boxed as its widget class */
    public function getNative(): ?GtkNative {}

    /**
     * gtk_widget_compute_bounds(): this widget's border box in $target's coordinates, written to $outBounds.
     * False when the two share no common ancestor.
     */
    public function computeBounds(GtkWidget $target, ?GrapheneRect &$outBounds): bool {}

    public function getFirstChild(): ?GtkWidget {}

    public function getNextSibling(): ?GtkWidget {}

    /** gtk_widget_get_display(): the display the widget is on. */
    public function getDisplay(): GdkDisplay {}

    /** gtk_widget_get_root(): the GtkRoot ancestor (a window), boxed as its widget class */
    public function getRoot(): ?GtkRoot {}
}

/** GtkNative: a widget with its own GdkSurface, implemented by GtkWindow and GtkPopover. */
interface GtkNative
{
    public static function getForSurface(GdkSurface $surface): ?GtkNative;

    public function realize(): void;

    public function unrealize(): void;

    public function getSurface(): ?GdkSurface;

    /** gtk_native_get_surface_transform(): the widget's origin in its surface, where event positions are, written to $x and $y. */
    public function getSurfaceTransform(?float &$x, ?float &$y): void;
}

/** GtkRoot: the root of a widget tree, implemented by GtkWindow. */
interface GtkRoot
{
    public function getDisplay(): GdkDisplay;

    public function setFocus(?GtkWidget $focus): void;

    public function getFocus(): ?GtkWidget;
}

/**
 * @not-serializable
 */
class GtkBox extends GtkWidget
{
    public static function new(GtkOrientation $orientation, int $spacing): GtkBox {}

    public function append(GtkWidget $child): void {}

    public function prepend(GtkWidget $child): void {}

    public function remove(GtkWidget $child): void {}

    public function insertChildAfter(GtkWidget $child, ?GtkWidget $sibling): void {}

    public function reorderChildAfter(GtkWidget $child, ?GtkWidget $sibling): void {}

    public function getSpacing(): int {}

    public function setSpacing(int $spacing): void {}

    public function getHomogeneous(): bool {}

    public function setHomogeneous(bool $homogeneous): void {}
}

/**
 * @not-serializable
 */
class GtkGrid extends GtkWidget
{
    public static function new(): GtkGrid {}

    public function attach(GtkWidget $child, int $column, int $row, int $width, int $height): void {}

    public function remove(GtkWidget $child): void {}

    public function getChildAt(int $column, int $row): ?GtkWidget {}

    public function getRowSpacing(): int|float {}

    public function setRowSpacing(int|float $spacing): void {}

    public function getColumnSpacing(): int|float {}

    public function setColumnSpacing(int|float $spacing): void {}
}

/**
 * @not-serializable
 */
class GtkFixed extends GtkWidget
{
    public static function new(): GtkFixed {}

    public function put(GtkWidget $child, float $x, float $y): void {}

    public function move(GtkWidget $child, float $x, float $y): void {}

    public function remove(GtkWidget $child): void {}

    /** @return array{float, float} */
    public function getChildPosition(GtkWidget $child): array {}
}

/**
 * @not-serializable
 */
class GtkOverlay extends GtkWidget
{
    public static function new(): GtkOverlay {}

    public function getChild(): ?GtkWidget {}

    public function setChild(?GtkWidget $child): void {}

    public function addOverlay(GtkWidget $widget): void {}

    public function removeOverlay(GtkWidget $widget): void {}

    public function getMeasureOverlay(GtkWidget $widget): bool {}

    public function setMeasureOverlay(GtkWidget $widget, bool $measure): void {}

    public function getClipOverlay(GtkWidget $widget): bool {}

    public function setClipOverlay(GtkWidget $widget, bool $clipOverlay): void {}
}

/**
 * @not-serializable
 */
class GtkFlowBox extends GtkWidget
{
    public static function new(): GtkFlowBox {}

    /** A widget that is not a GtkFlowBoxChild is wrapped in one. */
    public function insert(GtkWidget $child, int $position): void {}

    public function append(GtkWidget $child): void {}

    public function prepend(GtkWidget $child): void {}

    /** GTK 4.12. The child, or the GtkFlowBoxChild that wraps it. */
    public function remove(GtkWidget $child): void {}

    /** GTK 4.12. */
    public function removeAll(): void {}

    public function getChildAtIndex(int $idx): ?GtkFlowBoxChild {}

    public function getHomogeneous(): bool {}

    public function setHomogeneous(bool $homogeneous): void {}

    public function getRowSpacing(): int|float {}

    public function setRowSpacing(int|float $spacing): void {}

    public function getColumnSpacing(): int|float {}

    public function setColumnSpacing(int|float $spacing): void {}

    public function getMinChildrenPerLine(): int|float {}

    public function setMinChildrenPerLine(int|float $nChildren): void {}

    public function getMaxChildrenPerLine(): int|float {}

    public function setMaxChildrenPerLine(int|float $nChildren): void {}

    public function getSelectionMode(): GtkSelectionMode {}

    public function setSelectionMode(GtkSelectionMode $mode): void {}
}

/**
 * @not-serializable
 */
class GtkFlowBoxChild extends GtkWidget
{
    public static function new(): GtkFlowBoxChild {}

    public function getChild(): ?GtkWidget {}

    public function setChild(?GtkWidget $child): void {}

    public function isSelected(): bool {}

    public function changed(): void {}
}

/**
 * @not-serializable
 */
class GtkPopoverMenuBar extends GtkWidget
{
    public static function newFromModel(?GMenuModel $model): GtkPopoverMenuBar {}

    public function getMenuModel(): ?GMenuModel {}

    public function setMenuModel(?GMenuModel $model): void {}
}

/**
 * @not-serializable
 */
class GtkPopover extends GtkWidget implements GtkNative
{
    /**
     * gtk_widget_set_parent(), bound for popovers only: a popover is attached to any widget this way
     * and placed by itself. GTK answers a popover that has a parent with a critical. (GtkWidget has no unparent(): on a
     * container's child it leaves the container's pointers dangling.)
     */
    public function setParent(GtkWidget $parent): void {}

    /** gtk_widget_unparent(): takes the popover off the widget setParent() attached it to. */
    public function unparent(): void {}

    /** gtk_popover_set_pointing_to(): the rectangle, in its parent's coordinates, it points at; null unsets it. */
    public function setPointingTo(?GdkRectangle $rect): void {}

    /**
     * gtk_popover_get_pointing_to(): the rectangle written to $rect; false when none was set, with $rect
     * the parent's bounds. With neither a rectangle nor a parent, GTK logs a critical: false and a zeroed $rect.
     */
    public function getPointingTo(?GdkRectangle &$rect): bool {}

    public function setHasArrow(bool $hasArrow): void {}

    public function getHasArrow(): bool {}

    public function popup(): void {}

    public function popdown(): void {}

    public static function new(): GtkPopover {}

    public function setChild(?GtkWidget $child): void {}

    public function getChild(): ?GtkWidget {}

    /** An autohide popover grabs the keyboard while shown and closes on a click outside it. */
    public function setAutohide(bool $autohide): void {}

    public function getAutohide(): bool {}

    public function setPosition(GtkPositionType $position): void {}

    public function getPosition(): GtkPositionType {}
}

/**
 * @not-serializable
 */
class GtkPopoverMenu extends GtkPopover
{
    public static function newFromModel(?GMenuModel $model): GtkPopoverMenu {}

    public function getMenuModel(): ?GMenuModel {}
}
