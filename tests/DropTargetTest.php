<?php

declare(strict_types=1);

beforeEach(fn () => testApplication());

/** GDK's own calls for a GdkFileList in a GValue, which only a drop from outside the process makes otherwise. */
function gdk(): FFI
{
    static $gdk = null;

    return $gdk ??= FFI::cdef('
        typedef struct { size_t type; uint64_t data[2]; } GValue;
        size_t gdk_file_list_get_type(void);
        void *gdk_file_list_new_from_array(void **files, size_t count);
        GValue *g_value_init(GValue *value, size_t type);
        void g_value_take_boxed(GValue *value, void *boxed);
        void g_value_set_static_string(GValue *value, const char *string);
        size_t g_type_from_name(const char *name);
        void g_value_unset(GValue *value);
    ');
}

it('makes a drop target for a type and the actions it takes', function (): void {
    $target = GtkDropTarget::new('GdkFileList', GDK_ACTION_COPY | GDK_ACTION_MOVE);
    $made = $target->getActions();
    $target->setActions(GDK_ACTION_LINK);

    expect($target)->toBeInstanceOf(GtkEventController::class)
        ->and($made)->toBe(GDK_ACTION_COPY | GDK_ACTION_MOVE)
        ->and($target->getActions())->toBe(GDK_ACTION_LINK)
        ->and([GDK_ACTION_COPY, GDK_ACTION_MOVE, GDK_ACTION_LINK, GDK_ACTION_ASK])->toBe([1, 2, 4, 8]);
});

it('hands a drop handler the dropped files, which outlive the drop', function (): void {
    $target = GtkDropTarget::new('GdkFileList', GDK_ACTION_COPY);
    $window = GtkWindow::new();
    $window->addController($target);
    $dropped = null;
    g_signal_connect($target, 'drop', function (GtkDropTarget $on, mixed $value, float $x, float $y) use (&$dropped): bool {
        $dropped = [$on, $value, $x, $y];

        return true;
    });

    $files = [GFile::newForPath('/tmp/left'), GFile::newForPath('/tmp/ünï code')];
    $pointers = gdk()->new('void *[2]');
    foreach ($files as $index => $file) {
        $pointers[$index] = gdk()->cast('void *', $file->pointer());
    }
    $value = gdk()->new('GValue');
    gdk()->g_value_init(FFI::addr($value), gdk()->gdk_file_list_get_type());
    gdk()->g_value_take_boxed(FFI::addr($value), gdk()->gdk_file_list_new_from_array($pointers, 2));

    $taken = g_signal_emit_by_name($target, 'drop', gdk()->cast('intptr_t', FFI::addr($value))->cdata, 12.5, 40.0);
    gdk()->g_value_unset(FFI::addr($value));

    expect($taken)->toBeTrue()
        ->and($dropped[0])->toBe($target)
        ->and($dropped[1])->toBeInstanceOf(GdkFileList::class)
        ->and(array_map(fn (GFile $file): ?string => $file->getPath(), $dropped[1]->getFiles()))->toBe(['/tmp/left', '/tmp/ünï code'])
        ->and([$dropped[2], $dropped[3]])->toBe([12.5, 40.0]);
})->skip(! extension_loaded('ffi'), 'ext-ffi makes the value a drop carries');

it('hands a drop handler dropped text as a string', function (): void {
    $target = GtkDropTarget::new('gchararray', GDK_ACTION_COPY);
    $dropped = null;
    g_signal_connect($target, 'drop', function (GtkDropTarget $on, mixed $value) use (&$dropped): bool {
        $dropped = $value;

        return false;
    });

    $value = gdk()->new('GValue');
    gdk()->g_value_init(FFI::addr($value), gdk()->g_type_from_name('gchararray'));
    gdk()->g_value_set_static_string(FFI::addr($value), 'words');
    $taken = g_signal_emit_by_name($target, 'drop', gdk()->cast('intptr_t', FFI::addr($value))->cdata, 0.0, 0.0);

    expect($taken)->toBeFalse()
        ->and($dropped)->toBe('words');
})->skip(! extension_loaded('ffi'), 'ext-ffi makes the value a drop carries');

it('says why a file is not moved to the trash', function (): void {
    GFile::newForPath(sys_get_temp_dir().'/no-such-file-'.uniqid())->trash(null);
})->throws(GError::class);
