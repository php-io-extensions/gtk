<?php

declare(strict_types=1);

/*
 * GtkGLArea and GdkGLContext: the GL view a canvas lends. The area is realized
 * in a window, its context read, made current and checked through GDK itself.
 */

beforeEach(fn () => testApplication());

it('has no context before it is realized, and one after', function (): void {
    $window = GtkWindow::new();
    $area = GtkGLArea::new();
    $area->setAutoRender(false);
    $window->setChild($area);

    expect($area->getContext())->toBeNull();

    $window->present();
    iterateUntil(fn (): bool => $area->getRealized(), 3000);
    $context = $area->getContext();

    expect($context)->toBeInstanceOf(GdkGLContext::class)
        ->and($area->getError())->toBeNull()
        ->and((string) (new ReflectionMethod(GtkGLArea::class, 'getError'))->getReturnType())->toBe('?GError')
        ->and($context->realize())->toBeTrue()          // gdk_gl_context_realize() on a realized context answers TRUE
        ->and($area->getAutoRender())->toBeFalse();
    [$major, $minor] = $context->getVersion();
    expect($major)->toBeGreaterThanOrEqual(3)
        ->and($minor)->toBeInt()
        ->and($context->getApi())->toBeIn([GdkGLAPI::GL->value, GdkGLAPI::GLES->value])
        ->and($context->getUseEs())->toBe($context->getApi() === GdkGLAPI::GLES->value);
    $window->destroy();
});

it('takes its buffer, version and API settings', function (): void {
    $area = GtkGLArea::new();
    $area->setHasDepthBuffer(true);
    $area->setHasStencilBuffer(true);
    $area->setAllowedApis(GdkGLAPI::GL->value | GdkGLAPI::GLES->value);
    $area->setRequiredVersion(3, 2);

    expect($area->getHasDepthBuffer())->toBeTrue()
        ->and($area->getHasStencilBuffer())->toBeTrue()
        ->and($area->getAllowedApis())->toBe(3);

    // GTK stores any GdkGLAPI flags value.
    $area->setAllowedApis(8);
    expect($area->getAllowedApis())->toBe(8);
});

it('makes its context current and clears it', function (): void {
    $window = GtkWindow::new();
    $area = GtkGLArea::new();
    $window->setChild($area);
    $window->present();
    iterateUntil(fn (): bool => $area->getRealized(), 3000);

    GdkGLContext::clearCurrent();
    $before = GdkGLContext::getCurrent();
    $area->makeCurrent();
    $gdk = GdkGLContext::getCurrent();

    expect($before)->toBeNull()
        ->and($gdk?->pointer())->toBe($area->getContext()->pointer());

    $area->attachBuffers();
    expect($area->getError())->toBeNull()
        ->and(GdkGLContext::getCurrent()?->pointer())->toBe($area->getContext()->pointer());

    GdkGLContext::clearCurrent();
    expect(GdkGLContext::getCurrent())->toBeNull();
    $window->destroy();
});

it('emits render with the area and its context, and takes the handler\'s answer', function (): void {
    $window = GtkWindow::new();
    $area = GtkGLArea::new();
    $window->setChild($area);
    $seen = [];
    g_signal_connect($area, 'render', function (GtkGLArea $rendered, GdkGLContext $context) use (&$seen, $area): bool {
        $seen[] = [$rendered->pointer() === $area->pointer(), $context->pointer(), GdkGLContext::getCurrent()?->pointer()];

        return true;
    });
    $window->present();
    iterateUntil(function () use (&$seen): bool { return $seen !== []; }, 3000);
    $area->queueRender();
    $count = count($seen);
    iterateUntil(function () use (&$seen, $count): bool { return count($seen) > $count; }, 3000);

    expect(count($seen))->toBeGreaterThan($count)
        ->and($seen[0][0])->toBeTrue()
        ->and($seen[0][1])->toBe($area->getContext()->pointer())
        ->and($seen[0][2])->toBe($area->getContext()->pointer());
    $window->destroy();
});
