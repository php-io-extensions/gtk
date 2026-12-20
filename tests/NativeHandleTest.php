<?php

declare(strict_types=1);

it('boxes a macOS window surface as GdkMacosSurface and gives the address of its NSWindow', function (): void {
    $window = GtkApplicationWindow::new(testApplication());
    $window->setDefaultSize(200, 100);
    $window->present();
    iterateUntil(fn (): bool => $window->getRealized());
    $surface = $window->getSurface();

    expect($surface)->toBeInstanceOf(GdkMacosSurface::class)
        ->and($surface)->toBeInstanceOf(GdkSurface::class)
        ->and($surface->getNativeWindow())->toBeInt()->not->toBe(0)
        ->and($surface->getNativeWindow())->toBe($surface->getNativeWindow());

    $window->destroy();
})->skip(PHP_OS_FAMILY !== 'Darwin', 'GDK has its macOS backend on the Mac only');

it('boxes an X11 display and window surface by their backend and gives the Display address and the window id', function (): void {
    $window = GtkApplicationWindow::new(testApplication());
    $display = GdkDisplay::getDefault();

    if (! (PHP_OS_FAMILY === 'Linux' && $display instanceof GdkX11Display)) {
        $window->destroy();
        $this->markTestSkipped('GDK opened no X11 display here');
    }

    $window->present();
    iterateUntil(fn (): bool => $window->getRealized());
    $surface = $window->getSurface();

    expect($display->getXdisplay())->toBeInt()->not->toBe(0)
        ->and($surface)->toBeInstanceOf(GdkX11Surface::class)
        ->and($surface->getXid())->toBeInt()->not->toBe(0)
        ->and($surface->getXid())->toBe($surface->getXid())
        ->and($window->getDisplay())->toBe($display);

    $window->destroy();
});

it('boxes a Wayland display and window surface by their backend and gives their wl_display and wl_surface addresses', function (): void {
    $window = GtkApplicationWindow::new(testApplication());
    $display = GdkDisplay::getDefault();

    if (! (PHP_OS_FAMILY === 'Linux' && $display instanceof GdkWaylandDisplay)) {
        $window->destroy();
        $this->markTestSkipped('GDK opened no Wayland display here');
    }

    $window->present();
    iterateUntil(fn (): bool => $window->getRealized());
    $surface = $window->getSurface();

    expect($display->getWlDisplay())->toBeInt()->not->toBe(0)
        ->and($surface)->toBeInstanceOf(GdkWaylandSurface::class)
        ->and($surface->getWlSurface())->toBeInt()->not->toBe(0)
        ->and($surface->getWlSurface())->not->toBe($display->getWlDisplay());

    $window->destroy();
});
