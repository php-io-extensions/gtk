<?php

declare(strict_types=1);

// Site gtk-initialized (outcome 2): a widget or media constructor before gtk_init(). Task 1 probe C2.

beforeEach(fn () => requireProbeBuild());

it('refuses a widget before GTK is initialised, which GTK dies on (SIGSEGV) without the refusal', function (): void {
    $code = 'GtkBox::new(GtkOrientation::VERTICAL, 0); return "built";';

    $kept = gtkChild($code, null, init: false);
    $off = gtkChild($code, 'gtk-initialized', init: false);

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toContain('needs GTK initialised')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses a media file before GTK is initialised, which the media backend lookup traps on (SIGTRAP or SIGABRT) without the refusal', function (): void {
    $code = 'GtkMediaFile::newForFilename("/nope.mp4"); return "built";';

    $kept = gtkChild($code, null, init: false);
    $off = gtkChild($code, 'gtk-initialized', init: false);

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toContain('needs GTK initialised')
        ->and($off['signal'])->toBeIn([PROBE_SIGTRAP, PROBE_SIGABRT]);
});

// Sites gtk-initialized-popover, -menu-button, -list-view, -scrollbar and -image: each constructor goes
// through the gtk-initialized check. So do -flow-box and -flow-box-child.
it('refuses a widget made through its own site before GTK is initialised, which GTK dies on (SIGSEGV) without the refusal', function (string $code): void {
    $kept = gtkChild($code, null, init: false);
    $off = gtkChild($code, 'gtk-initialized', init: false);

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toContain('needs GTK initialised')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
})->with([
    'gtk-initialized-popover' => ['GtkPopover::new(); return "built";'],
    'gtk-initialized-menu-button' => ['GtkMenuButton::new(); return "built";'],
    'gtk-initialized-list-view' => ['GtkListView::new(null, null); return "built";'],
    'gtk-initialized-scrollbar' => ['GtkScrollbar::new(GtkOrientation::VERTICAL, null); return "built";'],
    'gtk-initialized-image' => ['GtkImage::newFromIconName("dialog-warning"); return "built";'],
    'gtk-initialized-button' => ['GtkButton::new(); return "built";'],
    'gtk-initialized-toggle-button' => ['GtkToggleButton::new(); return "built";'],
    'gtk-initialized-grid-view' => ['GtkGridView::new(null, null); return "built";'],
    'gtk-initialized-header-bar' => ['GtkHeaderBar::new(); return "built";'],
    'gtk-initialized-overlay' => ['GtkOverlay::new(); return "built";'],
    'gtk-initialized-flow-box' => ['GtkFlowBox::new(); return "built";'],
    'gtk-initialized-flow-box-child' => ['GtkFlowBoxChild::new(); return "built";'],
]);

// Site gtk-initialized-media-file: GtkMediaFile::new goes through the gtk-initialized check.
it('refuses an empty media file before GTK is initialised, which the media backend lookup traps on (SIGTRAP or SIGABRT) without the refusal', function (): void {
    $code = 'GtkMediaFile::new(); return "built";';

    $kept = gtkChild($code, null, init: false);
    $off = gtkChild($code, 'gtk-initialized', init: false);

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toContain('needs GTK initialised')
        ->and($off['signal'])->toBeIn([PROBE_SIGTRAP, PROBE_SIGABRT]);
});
