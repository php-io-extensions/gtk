# Log

## 2026-12-28

* **0.12.2**: `GtkDropTarget` (new, get/setActions), `GdkFileList::getFiles()`, `GFile::trash()`, `GtkNotebook::setTabReorderable()` and `getTabReorderable()`, `GDK_ACTION_*`. A GValue inside a GValue reaches a handler as what it holds, so a `drop` handler gets a `GdkFileList` or a string where it got an address. No refusal. `tests/DropTargetTest.php` makes the dropped value through ext-ffi.

## 2026-12-26

* The suite loads ext-gtk and nothing else. `GLAreaTest` reads the current context through `GdkGLContext::getCurrent()` where it called ext-opengl; the two `TextureTest` tests that took an address from ext-fb and the `GObjectTest` test that took an object from ext-gstreamer are gone, their calls covered by the tests beside them. On macOS GTK 4.24.2: 413 passed with only ext-gtk loaded.
* `WindowTest`'s focus test asserts GTK's contract in both window states: the window's focus widget is the entry's `GtkText` either way, and `has-focus` follows `is-active`.
* CI is one job per system: nine Linux jobs, each release (Trixie, Noble, Resolute) on each CPU (x86, Arm64, 32-bit ARM) in the release's own container with the PHPs its users install, and three macOS jobs on the runners `RUNNER_MACOS_15`, `RUNNER_MACOS_26` and `RUNNER_MACOS_27` name. Each job builds every PHP once, keeps the modules while the sources stand, and runs the suite under a time limit. On Linux `NativeHandleTest` runs again on GDK's Wayland backend under a headless compositor. The first PHP of each job is also built with `--enable-gtk-probes` and runs `tests/Probes`. A tag starts no suite.

## 2026-12-24

* **0.12.1**: `GtkCustomLayout::new` (three trampolines, the measure out-parameters by reference), `GtkLayoutManager::layoutChanged`, `GtkWidget` getRequestMode and sizeAllocate with enum `GtkSizeRequestMode`; `GtkButton::new` and `GtkToggleButton::new` (new sites `gtk-initialized-button`, `-toggle-button`: SIGSEGV before `gtk_init()`, probed in `tests/Probes/InitializedTest.php`); `GtkEditable` and `GtkLabel` width-chars and max-width-chars. `GtkLinkButton::new` takes a PHP default its parent forces. Every test file passes on the Mac (GTK 4.24.1, NTS and ZTS) and, with the probes, on x86_64 Ubuntu 24.04 (GTK 4.14.5, ZTS). [layout](architecture/layout.md), [callouts](architecture/callouts.md), [surface](api/surface.md)

## 2026-12-20

* GTK 0.12.0 preserves the full unsigned 32-bit range across [methods](api/surface.md) and [GValues](architecture/callouts.md). The [Pest 5 suite](runbooks/build.md) checks dispatch and widget state independently of machine speed. Linux CI installs the APT test dependencies, including the media backend.

## 2026-12-15

* **Media**: `GtkMediaStream` getVolume / setVolume, hasAudio, isPrepared, isSeeking; `GtkMediaFile::setFile()`; `GFile::newForUri()`; `GtkMediaControls` (new, getMediaStream, setMediaStream), passed straight through. No refusal, no version bump. `tests/VideoTest.php`; with `DialogsTest` and `SurfaceTest` 38 passed, 3 skipped on x86_64 Ubuntu 24.04 (GTK 4.14.5), NTS and ZTS. SUPPORT.md regenerated: 670 / 3798. [video](architecture/video.md), [surface](api/surface.md)

## 2026-12-11

* **GtkRevealer**: bound `GtkRevealerTransitionType` enum and `GtkRevealer` (`new`, `getChild`, `setChild`, `getRevealChild`, `setRevealChild`, `setTransitionType`, `setTransitionDuration`) 1:1 in `src/GtkControls.c` and `stubs/GtkControls.stub.php`, regenerated `stubs/GtkControls_arginfo.h`, built and installed for Homebrew PHP 8.4 NTS and ZTS via `install-macos.sh`. No version bump.

## 2026-12-10

* `GdkX11Surface::getXid()`, `GdkX11Display::getXdisplay()`, `GdkWaylandSurface::getWlSurface()`, `GdkWaylandDisplay::getWlDisplay()`: `gdk_x11_surface_get_xid`, `gdk_x11_display_get_xdisplay`, `gdk_wayland_surface_get_wl_surface`, `gdk_wayland_display_get_wl_display` (gdkx.h, gdkwayland.h), passed straight through as ints. Each class is declared under `#if defined(GDK_WINDOWING_X11)` or `_WAYLAND` and mapped to its GType. `config.m4` adds `gtk4-x11` and `gtk4-wayland` where pkg-config has them, for the Xlib and wayland-client headers those backends include. `tests/NativeHandleTest.php` checks each backend where GDK opened it. On x86_64 Ubuntu 24.04, GTK 4.14.5, PHP 8.4 NTS and ZTS: under X11 the touched files are 54 passed, 2 skipped; under headless weston the Wayland test passes, and `WindowTest`'s focus test fails because weston gives the window no seat to activate it. [surface](api/surface.md)
* `GdkMacosSurface::getNativeWindow()`: `gdk_macos_surface_get_native_window` (gdkmacossurface.h, GTK 4.8), the NSWindow's address as an int, passed straight through. The class is declared under `#if defined(GDK_WINDOWING_MACOS)` and mapped to its GType, so a window surface on the Mac boxes as it. `SurfaceTest` builds a block under `GDK_WINDOWING_MACOS` on the Mac only and one under `GDK_WINDOWING_X11` or `_WAYLAND` on Linux only. `tests/NativeHandleTest.php`; with `SurfaceTest`, `LayoutTest` and `WindowTest`, 54 passed on Homebrew PHP 8.4 NTS and ZTS against GTK 4.24.1. [surface](api/surface.md)

## 2026-11-28

* **Version**: 0.11.3 in `PHP_GTK_VERSION` (`php_gtk.h`), the version test, the README and AGENTS; nothing else changed.

## 2026-11-27

* `GObject::fromPointer()` (glue, Angel 2026-11-27): the object at another extension's address, boxed with PHP's own reference; a floating reference stays floating. `tests/GObjectTest.php`, with an ext-gstreamer playbin read through `g_object_get_property`. [object model](architecture/object-model.md), [surface](api/surface.md)
* `GtkImage` setFromIconName, passed straight through; the `GtkImage` row the surface and README lacked. `tests/ControlsTest.php`. [surface](api/surface.md)
* `GtkDropDown` setFactory and setListFactory, passed straight through. Measured: GTK binds the button's item once the drop-down is shown, not when the factory is set. `tests/ControlsTest.php`. [surface](api/surface.md)

## 2026-11-26

* `GtkFlowBox` (new, insert, append, prepend, remove, removeAll, getChildAtIndex, homogeneous, row / column spacing, min / max children per line, selection mode) with enum `GtkSelectionMode`, and `GtkFlowBoxChild` (new, getChild / setChild, isSelected, changed). `gtk_flow_box_child_get_index` is left unbound: on a child that left its box GTK reads a freed iter and dies (SIGSEGV, probed through a script). No refusal yet. `GtkFlowBox::new` and `GtkFlowBoxChild::new` before `gtk_init()` are SIGSEGV (probed, exit 139): each refuses through its own site, `gtk-initialized-flow-box` and `gtk-initialized-flow-box-child`, with its case in `tests/Probes/InitializedTest.php`. `tests/FlowBoxTest.php`. SUPPORT.md regenerated: 654 / 3798.

* `GtkConstraintLayout` (new, addConstraint, addGuide), `GtkConstraint::new`, `GtkConstraintGuide` (new, setNatSize, setMaxSize), enums `GtkConstraintAttribute`, `GtkConstraintRelation`, `GtkConstraintStrength`, base class `GtkLayoutManager`, interface `GtkConstraintTarget` on `GtkWidget` and `GtkConstraintGuide`; `GtkWidget` getLayoutManager / setLayoutManager. The transfer-full parameters take a reference for GTK and leave the PHP object its own. No refusal. `tests/ConstraintLayoutTest.php`. SUPPORT.md regenerated: 630 / 3798.

## 2026-11-25

* `GtkOverlay` getMeasureOverlay / setMeasureOverlay, getClipOverlay / setClipOverlay (per overlay child). `GtkWidget` getOverflow / setOverflow with enum `GtkOverflow` (VISIBLE, HIDDEN), getCanTarget / setCanTarget. No refusal. `tests/OverlayTest.php` (an unmeasured 200x100 overlay child leaves the natural size of an overlay with an empty main child 0; measured, it is at least 200x100), `tests/LayoutTest.php`. SUPPORT.md regenerated: 621 / 3798.

## 2026-11-24

* `GtkWidget` setCursorFromName, setTooltipText / getTooltipText (null unsets both). `GtkEntry` getHasFrame / setHasFrame, getMaxLength / setMaxLength (GTK clamps to 0..65535 and truncates the text; an int outside C `int` is a `ValueError`), getActivatesDefault / setActivatesDefault, setIconFromIconName with enum `GtkEntryIconPosition`. New interface `GtkEditable` (getEditable / setEditable), implemented by `GtkEntry`, its bodies registered with the interface as `GtkNative`'s are. No refusal. `tests/EntryTest.php`. SUPPORT.md regenerated: 613 / 3798 (it also picks up the bindings since 2026-11-07).

## 2026-11-10

* **Version**: 0.11.2 in `PHP_GTK_VERSION` (`php_gtk.h`) and the version test. It carries the bindings logged since 0.11.1: `GtkWidget` opacity, `GtkGridView`, `GtkHeaderBar`, `GtkWindow` titlebar, `GtkToggleButton::setGroup`, `GtkOverlay`, `GtkLabel` lines, `GtkImage` setFromFile and pixel size.

* `GtkImage` setFromFile (a file GTK cannot read shows `image-missing`), getPixelSize / setPixelSize, no refusal. `tests/OverlayTest.php`.

* `GtkLabel` getLines / setLines (`gtk_label_get_lines`, `gtk_label_set_lines`), no refusal. `tests/OverlayTest.php`.

* `GtkOverlay` (new, getChild / setChild, addOverlay, removeOverlay). `tests/OverlayTest.php`. New site `gtk-initialized-overlay` (the constructor before `gtk_init()` is SIGSEGV; probe in `tests/Probes/InitializedTest.php`).

* `GtkGridView` (new, min/max columns, single-click activate; signal `activate`), `GtkHeaderBar` (new, packStart, packEnd, title widget, show title buttons), `GtkWindow` getTitlebar / setTitlebar, `GtkToggleButton::setGroup`. `tests/GridViewAndHeaderBarTest.php`. New sites `gtk-initialized-grid-view` and `-header-bar` (each constructor before `gtk_init()` is SIGSEGV; probes in `tests/Probes/InitializedTest.php`).

## 2026-11-09

* `GtkWidget` `getOpacity` / `setOpacity` (`gtk_widget_get_opacity`, `gtk_widget_set_opacity`), no refusal. `tests/LayoutTest.php` (11 passed, NTS): a widget takes the opacity it is set to in GTK's 8-bit steps, and GTK clamps 3.0 to 1.0.

## 2026-11-08

* **Version**: 0.11.1 in `PHP_GTK_VERSION` (`php_gtk.h`) and the version test; nothing else changed.

## 2026-11-06

* GSettings (GIO, in scope by AGENTS.md rule 2): `GSettingsSchemaSource` (`getDefault`, `lookup`; reference counted, the default source boxed with its own reference), `GSettingsSchema` (`hasKey`; unreffed with the object), `GSettings` (a `GObject`: `new`, `getBoolean`, `getInt`, `getUint`, `getDouble`, `getString`). New source `src/GSettings.c`; no new pkg-config module. New sites `gsettings-schema-installed`, `gsettings-schema-path` and `gsettings-key-in-schema-boolean`, `-int`, `-uint`, `-double`, `-string` (each `g_error` in GIO: SIGTRAP; one marker id per line, so one per getter; probes in `tests/Probes`). A key of another type is GLib's critical and 0 or null, passed through. Tests run on Linux only (`tests/SettingsTest.php`, fixture schemas in `tests/fixtures/settings`, found through `GSETTINGS_SCHEMA_DIR` in a child process).

## 2026-11-04

* Pango (in scope by AGENTS.md rule 2): `PangoLanguage` (fromString, toString; Pango's own, nothing freed), `PangoFontDescription` (fromString; freed with the object), `PangoContext` getMetrics and loadFont, `PangoFontMetrics` ascent, descent, height and approximate char width (Pango units; unreffed with the object; a cached metrics already boxed keeps one reference), `PangoFont` getFace, `PangoFontFace` getFamily, `PangoFontFamily` isMonospace, `PangoTabArray` new, setTab, getTab (out-params by reference) and getPositionsInPixels (freed with the object), `PangoTabAlign`, `PANGO_SCALE`. `GtkWidget` getPangoContext; `GtkTextView` setTabs and getTabs (a copy, null for the default tabs). New source `src/Pango.c`; Pango comes from GTK's own pkg-config. 572 / 3798 (Pango is outside the badge's library set).

## 2026-10-28

* **Version**: 0.11.0 in `PHP_GTK_VERSION` (`php_gtk.h`); `branch-alias` `dev-main` is `0.11.x-dev`. Promoted with the Venusian 0.11 ecosystem. No API or behaviour change. Built and loaded on Homebrew PHP 8.4 NTS and ZTS (364 passed, 33 skipped each, `XDEBUG_MODE=off`), the Pi on 8.4 ZTS with GTK 4.18.6 (365 passed, 32 skipped) and an x86_64 8.4 NTS box with GTK 4.14.5 / GLib 2.80.0 (356 passed, 37 skipped, 4 failed): the four assert 4.18-era GTK and GLib output — `unselectAll` returning true, the `gdk_memory_texture_new` critical text, and GLib's "requires valid UTF-8" warning.

## 2026-10-27

* `GtkImage` newFromIconName and getIconName (new site `gtk-initialized-image`: the constructor before `gtk_init()` is SIGSEGV); `GtkFileFilter` new, name (+set), addPattern; `GListStore` new (a GType name; an unregistered name is GLib's critical and null) and append; `GtkFileDialog` filters (+set); `GdkClipboard` readTextAsync and readTextFinish, getFormats; `GdkContentFormats` containMimeType (boxed, made by getFormats only). 569 / 3798. [surface](api/surface.md)

## 2026-10-23

* `GtkPopover` new, child, autohide, position (`GtkPositionType`); `GtkMenuButton`, `GtkScrollbar`, `GtkListView`; `GtkButton` child and frame; `GtkAdjustment` new and configure; `GtkNotebook::insertPage`; `GdkSurface::getScale`; `GMenu::insertItem`; `GMenuModel::getItemAttributeValue`. New sites `gtk-initialized-popover`, `-menu-button`, `-list-view`, `-scrollbar` (each through the `gtk-initialized` check) and `menu-model-item-index` (GMenu reads its item array at the index unchecked: SIGSEGV). [surface](api/surface.md)

## 2026-10-22

* `GtkWidget::childFocus(GtkDirectionType): bool` (`gtk_widget_child_focus`) and the `GtkDirectionType` enum. No new site. [surface](api/surface.md)
* Coverage: `scripts/support.php` writes `SUPPORT.md` (every live GTK, GDK and GSK member from the GIR files, bound or not; a stub method on a subclass counts for the ancestor's member) and the README API badge; `--check` compares without the date. 525 / 3798 on GTK 4.24.1.
* 0.10.3: `g_object_new_with_properties` (values converted as `g_object_set_property` converts them); `GtkAlertDialog` (made with it: `gtk_alert_dialog_new` is a printf and is not bound, Angel's ruling after ext-guard required its `...`), `GtkFileDialog`, `GtkFileLauncher`, `GFile` (`GLocalFile`, `GDaemonFile`, `GDummyFile` map to it), `GListStore`, `GdkClipboard`, `GdkDisplay::getClipboard`. Every async call shares `phpgtk_async_ready`. No new site. [surface](api/surface.md)

## 2026-10-20

* 0.10.3: `GtkWindowGroup` (`new`, `addWindow`, `removeWindow`), `GtkWindow` `getDefaultWidget` / `setDefaultWidget` / `getGroup`; `GtkShortcutController` (a `GListModel`), `GtkShortcut`, `GtkShortcutTrigger::parseString`, `GtkShortcutAction::activate`, `GtkCallbackAction` (a `GtkShortcutFunc` trampoline, released at finalize), `GtkShortcutScope`, `GtkShortcutActionFlags`. No new site. [surface](api/surface.md), [callouts](architecture/callouts.md)

## 2026-10-18

* 0.10.3: `GtkTreeListModel` (create-func trampoline, released at finalize), `GtkTreeListRow`, `GtkTreeExpander` (`gtk-initialized-tree-expander` site), `GtkScrollInfo` (boxed, `PHPGTK_SCROLL_INFO`), `GtkColumnView::scrollTo`, `GTK_LIST_SCROLL_*`. [surface](api/surface.md), [callouts](architecture/callouts.md)

## 2026-10-17

* 1:1 with GTK, 0.10.2. GTK's own answers pass through; refusals are only the probe-backed crash guards, each a `bindings.json` site with a `tests/Probes` test; `--enable-gtk-probes` builds the switch. [errors and threads](architecture/errors-and-threads.md), [build](runbooks/build.md)
* Native shapes: out-parameters by reference with the gboolean returned (`computePoint`, `computeBounds`, `getPosition`, `getSurfaceTransform`, `getSelectionBounds`, `getIterAtLine*`, `getLineYrange`, `getPointingTo`); GObject interfaces (`GAction`, `GActionMap`, `GActionGroup`, `GListModel`, `GtkSelectionModel`, `GdkPaintable`, `GtkStyleProvider`, `GtkNative`, `GtkRoot`), native-only; graphene and `GdkRectangle` structs; `GBytes`; `getText` over iters; native NULL as null. [surface](api/surface.md), [object model](architecture/object-model.md)
* Removed: `gtk_media_backend_available()` (`GtkMediaFile::new()->typeName()`), `GtkWidget::getSurface` (on `GtkNative`). [video](architecture/video.md), [layout](architecture/layout.md)
* Glue forwards only: one PHP → GValue converter for handler returns, emit and set_property; GtkTextIter, GBytes and GParamSpec signal arguments as objects; a callback dispatched off its owner thread is dropped; `GtkUriLauncher::launch` takes a null callback. [callouts](architecture/callouts.md)

## 2026-10-16

* `GtkPaned` and `GtkNotebook`. 0.10.2. [surface](api/surface.md)
* Builds against a PHP whose ext/sockets is shared (Debian and Ubuntu packages leave HAVE_SOCKETS out of php_config.h). 0.10.2.

## 2026-10-14

* GtkTextIter (a copied boxed kind), GtkTextMark, GtkTextTag, GtkTextTagTable, GtkAdjustment; buffer tags, iters, selection and insert mark; text view monospace, cursor visibility and line y-range; scrolled-window adjustments; g_object_set_property. 0.10.1. [surface](api/surface.md)
* g_signal_emit_by_name refuses an int that does not fit its parameter's C type, through the same check g_object_set_property uses. [surface](api/surface.md)

## 2026-10-10

* GtkLinkButton, GtkLabel markup and current URI, GCancellable, GAsyncResult, GtkUriLauncher (ext-gtk's first ready callback); GdkGLContext::realize frees its GError (toolkit links). [surface](api/surface.md)
* `GtkWindow::getFocus`, `GtkWidget::grabFocus`/`hasFocus` for the Edit menu and Mac text keys (HumanInput slice 29). [surface](api/surface.md)

## 2026-10-09

* [Surface](api/surface.md): GtkPopover and GtkPopoverMenu with their own setParent / unparent (popovers only; GtkWidget still has no unparent), GtkGesture::setState and GtkEventSequenceState. For context menus (HumanInput slice 27).
* [Surface](api/surface.md): g_set_prgname / g_get_prgname: GTK's X11 WM_CLASS follows the program name.
* [Surface](api/surface.md): event controllers for HumanInput's gtk engine. GtkEventController and its key, motion, scroll and focus controllers; GtkGesture, GtkGestureSingle, GtkGestureClick; GtkWidget add/removeController; gdk_keyval_to_unicode and gdk_keyval_to_lower; GtkPropagationPhase and GdkScrollUnit; the scroll-flag and modifier-mask constants. Signals hand keyvals, keycodes and modifier state over as ints.
* [Surface](api/surface.md): GtkEventController::getCurrentEvent(), GdkEvent and GdkScrollEvent; on GTK 4.20+ GdkScrollEvent::getRelativeDirection() and GdkScrollRelativeDirection, so a reader can undo natural scrolling. SurfaceTest skips stub blocks the running GTK is older than.
* [Surface](api/surface.md): GtkEventControllerLegacy; GdkEvent getEventType/getPosition/getPointerEmulated, GdkButtonEvent, GdkTouchEvent, GdkEventType; GtkIMContext and GtkIMMulticontext; GtkWidget::computePoint, GtkWindow::getSurfaceTransform. Signal GdkEvent arguments arrive as GdkEvent objects.
* [Surface](api/surface.md): GtkWidget::pick and GTK_PICK_*; GdkEvent::getModifierState; GtkGestureSingle touch_only; GtkGestureLongPress. For right-click mail (HumanInput slice 26).
* [Surface](api/surface.md): GtkSettings::getDefault and g_object_get_property, so a reader takes gtk-long-press-time and gtk-dnd-drag-threshold from GTK.
* [Surface](api/surface.md): GdkDisplay::sync. GTK 4.18's Wayland input method binds its text-input on a round trip after the display's first use of it; a context focused before then stays GTK's focus past its finalize and the next focused window crashes. The IM test focuses with no client widget. Suite 165 + 5 skipped on Homebrew PHP 8.4 NTS and ZTS, 167 + 1 on the Pi.

## 2026-10-06

* `GdkDmabufTextureBuilder::build()` takes a destroy callback (GTK's destroy notify); `GdkDmabufFormats` from `GdkDisplay::getDmabufFormats()`; `GtkWidget::getDisplay()`. Suite 145 + 5 skipped on Homebrew PHP 8.4 NTS and ZTS, 150 on the Pi. [surface](api/surface.md)
* `GdkDmabufTextureBuilder` (Linux, GTK 4.14+): a texture over a dmabuf, the fd borrowed. `SurfaceTest` skips Linux-only stub blocks elsewhere. Suite 142 + 4 skipped on Homebrew PHP 8.4 NTS and ZTS, 146 on the Pi. [surface](api/surface.md)
* GL views: `GtkGLArea` and `GdkGLContext` with `GdkGLAPI`; the `render` signal hands PHP the area and its context, the context current and the area's framebuffer bound. Suite 143 on Homebrew PHP 8.4 NTS and ZTS (1 skipped there) and on the Pi. [surface](api/surface.md)

## 2026-10-04

* Extension version is 0.10.1. Memory textures from an address: `GdkMemoryTexture::new()` takes `string|int` bytes, an address trusted to hold the rows the width, height and stride name. New `GdkMemoryTextureBuilder` (GTK 4.16+, compiled only when headers are 4.16+): fluent setters, `setBytes` from a string or an address with a byte count, `setUpdateRegion` of `[x, y, width, height]` rects, `build(): ?GdkTexture` (null when unset). [surface](api/surface.md)

## 2026-10-03

* Pixels from bytes: `GdkTexture`, `GdkMemoryTexture::new()`, `GdkMemoryFormat`; `GtkPicture` set_paintable and can_shrink; `GtkWidget::getScaleFactor()`. [surface](api/surface.md)

## 2026-10-02

* [Surface](api/surface.md): widget alignment, sizing, margins, CSS classes; GtkBox ordering; GtkGrid, GtkFixed; GtkCssProvider, GdkDisplay, style-context functions; GdkSurface. New concept [layout and styling](architecture/layout.md).
* [Surface](api/surface.md): GtkLabel, GtkButton, GtkCheckButton, GtkSwitch, GtkToggleButton, GtkEntry/GtkEntryBuffer, GtkTextView/GtkTextBuffer, GtkScale, GtkWidget activate.
* [Surface](api/surface.md): GtkDropDown, GtkStringList, GtkStringObject, GtkCalendar, GDateTime (new boxed kind, [object model](architecture/object-model.md)), GtkProgressBar, GtkSpinner, GtkPicture, GtkSeparator, GtkScrolledWindow.
* [Surface](api/surface.md): GtkColumnView, GtkColumnViewColumn, GtkSignalListItemFactory, GtkListItem, GtkSingleSelection; (transfer full) arguments in [object model](architecture/object-model.md).
* [Surface](api/surface.md): GtkMediaStream, GtkMediaFile, GtkVideo, `gtk_media_backend_available()`; installers check or warn about the media backend. New concept [video and the media backend](architecture/video.md).
* Review fixes: `gtk_widget_unparent` dropped; entry and text buffer lengths and UTF-8, scale ranges, list positions, native int ranges, child parents and column membership refused before GTK asserts; GTK floor raised to 4.12 for `gtk_css_provider_load_from_string`.

## 2026-10-01

* Runbook [adding a binding](runbooks/adding-a-binding.md).
* [Surface](api/surface.md): GtkWidget, GtkWindow, GtkApplicationWindow, GtkAboutDialog, GtkBox, GtkPopoverMenuBar, GMenuModel/GMenu/GMenuItem, GSimpleAction/GSimpleActionGroup, GVariant, GtkOrientation, GtkApplication window and menubar calls. [Object model](architecture/object-model.md): GVariant kind and constructor ownership.
* [Surface](api/surface.md): GtkWidget get_realized/get_mapped. [Errors and threads](architecture/errors-and-threads.md): widget constructors refuse an uninitialised GTK.
* [Surface](api/surface.md): GApplication GActionMap/GActionGroup calls (the "app" actions).

## 2026-09-30

* Bundle created with ext-gtk 0.10.0: [surface](api/surface.md), [object model](architecture/object-model.md), [callouts](architecture/callouts.md), [errors and threads](architecture/errors-and-threads.md), [build](runbooks/build.md).
