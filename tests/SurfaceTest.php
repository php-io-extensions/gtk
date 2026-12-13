<?php

declare(strict_types=1);

/*
 * Every stub declaration is what the loaded extension exposes: the stubs are
 * the source of truth, so a binding missing from the build fails here.
 */

function stubDeclarations(): array
{
    $declared = ['functions' => [], 'classes' => []];

    foreach (glob(__DIR__ . '/../stubs/*.stub.php') as $stub) {
        $class = null;
        // A block under `#if … defined(__linux__)` is built on Linux only, one under
        // `#if GTK_CHECK_VERSION(major, minor, micro)` only against that GTK or newer, and one under
        // `#if defined(GDK_WINDOWING_<BACKEND>)` only where GDK has that backend: macOS on the Mac,
        // X11 and Wayland on Linux.
        $absent = false;
        foreach (file($stub) as $line) {
            if (preg_match('/^#if\b/', $line)) {
                $absent = (str_contains($line, '__linux__') && PHP_OS_FAMILY !== 'Linux')
                    || (str_contains($line, 'GDK_WINDOWING_MACOS') && PHP_OS_FAMILY !== 'Darwin')
                    || (preg_match('/GDK_WINDOWING_(X11|WAYLAND)/', $line) === 1 && PHP_OS_FAMILY !== 'Linux')
                    || (preg_match('/GTK_CHECK_VERSION\((\d+),\s*(\d+),\s*(\d+)\)/', $line, $v) === 1
                        && version_compare(gtk_get_major_version().'.'.gtk_get_minor_version().'.'.gtk_get_micro_version(), "{$v[1]}.{$v[2]}.{$v[3]}", '<'));
            } elseif (preg_match('/^#endif/', $line)) {
                $absent = false;
            }
            if ($absent) {
                $class = null;

                continue;
            }
            if (preg_match('/^(?:final\s+)?(?:class|enum|interface)\s+(\w+)/', $line, $m)) {
                $class = $m[1];
                $declared['classes'][$class] ??= [];
            } elseif (preg_match('/^function\s+(\w+)/', $line, $m)) {
                $declared['functions'][] = $m[1];
            } elseif ($class !== null && preg_match('/^\s+(?:public|private)\s+(?:static\s+)?function\s+(\w+)/', $line, $m)) {
                $declared['classes'][$class][] = $m[1];
            }
        }
    }

    return $declared;
}

it('exposes every function, class, enum and method the stubs declare', function (): void {
    $declared = stubDeclarations();

    foreach ($declared['functions'] as $function) {
        expect(function_exists($function))->toBeTrue("{$function}() is missing");
    }

    foreach ($declared['classes'] as $class => $methods) {
        expect(class_exists($class) || enum_exists($class) || interface_exists($class))->toBeTrue("{$class} is missing");

        foreach ($methods as $method) {
            expect(method_exists($class, $method))->toBeTrue("{$class}::{$method}() is missing");
        }
    }
});

it('reports its version', function (): void {
    expect(phpversion('gtk'))->toBe('0.11.3');
});

it('keeps the native class hierarchy', function (): void {
    expect(get_parent_class(GtkApplication::class))->toBe(GApplication::class)
        ->and(get_parent_class(GApplication::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkException::class))->toBe(RuntimeException::class)
        ->and(get_parent_class(GError::class))->toBe(RuntimeException::class)
        ->and(get_parent_class(GtkWidget::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkWindow::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkApplicationWindow::class))->toBe(GtkWindow::class)
        ->and(get_parent_class(GtkAboutDialog::class))->toBe(GtkWindow::class)
        ->and(get_parent_class(GtkBox::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkGrid::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkFixed::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkCssProvider::class))->toBe(GObject::class)
        ->and(get_parent_class(GdkDisplay::class))->toBe(GObject::class)
        ->and(get_parent_class(GdkSurface::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkLabel::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkButton::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkCheckButton::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkSwitch::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkToggleButton::class))->toBe(GtkButton::class)
        ->and(get_parent_class(GtkEntry::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkEntryBuffer::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkTextView::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkTextBuffer::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkScale::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkStringList::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkStringObject::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkDropDown::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkCalendar::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkProgressBar::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkSpinner::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkPicture::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkSeparator::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkScrolledWindow::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkPaned::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkNotebook::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GDateTime::class))->toBeFalse()
        ->and(get_parent_class(GtkTextIter::class))->toBeFalse()
        ->and(get_parent_class(GtkTextMark::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkTextTag::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkTextTagTable::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkAdjustment::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkListItemFactory::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkSignalListItemFactory::class))->toBe(GtkListItemFactory::class)
        ->and(get_parent_class(GtkListItem::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkColumnViewColumn::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkColumnView::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkSingleSelection::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkMediaStream::class))->toBe(GObject::class)
        ->and(get_parent_class(GtkMediaFile::class))->toBe(GtkMediaStream::class)
        ->and(get_parent_class(GtkVideo::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GtkPopoverMenuBar::class))->toBe(GtkWidget::class)
        ->and(get_parent_class(GMenu::class))->toBe(GMenuModel::class)
        ->and(get_parent_class(GMenuItem::class))->toBe(GObject::class)
        ->and(get_parent_class(GSimpleAction::class))->toBe(GObject::class)
        ->and(get_parent_class(GSimpleActionGroup::class))->toBe(GObject::class);
});

it('keeps the native interfaces each class implements', function (): void {
    $implements = [
        GSimpleAction::class => [GAction::class],
        GSimpleActionGroup::class => [GActionGroup::class, GActionMap::class],
        GApplication::class => [GActionGroup::class, GActionMap::class],
        GtkApplication::class => [GActionGroup::class, GActionMap::class],
        GtkApplicationWindow::class => [GtkNative::class, GtkRoot::class, GActionGroup::class, GActionMap::class],
        GtkWindow::class => [GtkNative::class, GtkRoot::class],
        GtkAboutDialog::class => [GtkNative::class, GtkRoot::class],
        GtkPopover::class => [GtkNative::class],
        GtkPopoverMenu::class => [GtkNative::class],
        GdkTexture::class => [GdkPaintable::class],
        GdkMemoryTexture::class => [GdkPaintable::class],
        GtkMediaStream::class => [GdkPaintable::class],
        GtkMediaFile::class => [GdkPaintable::class],
        GtkCssProvider::class => [GtkStyleProvider::class],
        GtkSettings::class => [GtkStyleProvider::class],
        GtkStringList::class => [GListModel::class],
        GtkEntry::class => [GtkEditable::class],
        GtkSingleSelection::class => [GListModel::class, GtkSelectionModel::class],
    ];

    foreach ($implements as $class => $interfaces) {
        foreach ($interfaces as $interface) {
            expect(is_subclass_of($class, $interface))->toBeTrue("{$class} implements {$interface}");
        }
        expect((new ReflectionClass($class))->isAbstract())->toBeFalse("{$class} is concrete");
    }

    expect(is_subclass_of(GtkSelectionModel::class, GListModel::class))->toBeTrue()
        ->and(is_subclass_of(GtkWidget::class, GtkNative::class))->toBeFalse();
});

it('cannot construct native wrappers from PHP', function (string $class): void {
    expect(fn () => new $class())->toThrow(Error::class);
})->with([GObject::class, GApplication::class, GtkApplication::class, GMainContext::class, GtkWidget::class, GtkWindow::class, GMenu::class, GVariant::class, GDateTime::class, GtkTextIter::class, GBytes::class, CairoRegion::class, GParamSpec::class]);

it('refuses to clone or serialize a native wrapper', function (): void {
    $ctx = GMainContext::default();

    expect(fn () => clone $ctx)->toThrow(Error::class)
        ->and(fn () => serialize($ctx))->toThrow(Exception::class);
});
