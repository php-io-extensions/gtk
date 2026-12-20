<?php

declare(strict_types=1);

beforeEach(fn () => drainContext());

it('hands back one PHP object for the default context', function (): void {
    expect(GMainContext::default())->toBe(GMainContext::default())
        ->and(GMainContext::default()->pointer())->not->toBe(0)
        ->and(GMainContext::getThreadDefault())->toBeNull();
});

it('has nothing pending once drained and does not dispatch on a non-blocking iteration', function (): void {
    $ctx = GMainContext::default();

    expect($ctx->pending())->toBeFalse()
        ->and($ctx->iteration(false))->toBeFalse();
});

it('wakes a blocking iteration without dispatching a source', function (): void {
    $run = gtkChild(<<<'PHP'
        $ctx = GMainContext::default();
        drainContext();
        $ctx->wakeup();

        return $ctx->iteration(true);
        PHP, init: false);

    expect($run['survived'])->toBeTrue()
        ->and($run['result'])->toBeFalse();
});

it('acquires and releases ownership', function (): void {
    $ctx = GMainContext::default();

    expect($ctx->acquire())->toBeTrue()
        ->and($ctx->isOwner())->toBeTrue();

    $ctx->release();
});
