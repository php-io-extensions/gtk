<?php

declare(strict_types=1);

beforeEach(fn () => testApplication());

it('round-trips the full guint range through a setter and a GValue', function (int|float $duration): void {
    $revealer = GtkRevealer::new();
    $revealer->setTransitionDuration($duration);
    expect(g_object_get_property($revealer, 'transition-duration'))->toBe($duration);

    $revealer->setTransitionDuration(1);
    g_object_set_property($revealer, 'transition-duration', $duration);
    expect(g_object_get_property($revealer, 'transition-duration'))->toBe($duration);
})->with([0, 2_147_483_647, 2_147_483_648, 4_294_967_295]);

it('preserves GTK’s invalid list position across selection changes', function (): void {
    $selection = GtkSingleSelection::new(GtkStringList::new(['one']));
    $selection->setAutoselect(false);
    $selection->setCanUnselect(true);
    $selection->setSelected(GTK_INVALID_LIST_POSITION);

    expect(GTK_INVALID_LIST_POSITION)->toBe(4_294_967_295)
        ->and($selection->getSelected())->toBe(GTK_INVALID_LIST_POSITION)
        ->and(g_object_get_property($selection, 'selected'))->toBe(GTK_INVALID_LIST_POSITION);

    $selection->setSelected(0);
    expect($selection->getSelected())->toBe(0);
});

it('rejects unsigned overflow and fractions without changing the property', function (): void {
    $revealer = GtkRevealer::new();
    $revealer->setTransitionDuration(25);

    expect(fn () => $revealer->setTransitionDuration(-1))->toThrow(ValueError::class)
        ->and(fn () => $revealer->setTransitionDuration(4_294_967_296))->toThrow(ValueError::class)
        ->and(fn () => $revealer->setTransitionDuration(2_147_483_648.5))->toThrow(TypeError::class)
        ->and(fn () => g_object_set_property($revealer, 'transition-duration', -1))->toThrow(ValueError::class)
        ->and(g_object_get_property($revealer, 'transition-duration'))->toBe(25);
});

it('passes a wide guint through signal emission and the callback', function (): void {
    $view = GtkListView::new(null, null);
    $seen = [];
    g_signal_connect($view, 'activate', function (GtkListView $view, int|float $position) use (&$seen): void {
        $seen[] = $position;
    });

    g_signal_emit_by_name($view, 'activate', 4_000_000_000);

    expect($seen)->toBe([4_000_000_000])
        ->and(fn () => g_signal_emit_by_name($view, 'activate', -1))->toThrow(ValueError::class, 'does not fit the guint');
});
