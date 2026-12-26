<?php

declare(strict_types=1);

beforeEach(fn () => testApplication());

/** A layout that asks for half as much height as it is given width, and lays every child at $place. */
function halfHighLayout(?GdkRectangle $place = null): GtkCustomLayout
{
    return GtkCustomLayout::new(
        fn (GtkWidget $widget): GtkSizeRequestMode => GtkSizeRequestMode::HEIGHT_FOR_WIDTH,
        function (GtkWidget $widget, GtkOrientation $orientation, int $forSize, int &$minimum, int &$natural, int &$minimumBaseline, int &$naturalBaseline): void {
            $minimum = $orientation === GtkOrientation::VERTICAL ? intdiv(max($forSize, 0), 2) : 10;
            $natural = max($minimum, $orientation === GtkOrientation::VERTICAL ? 0 : 200);
        },
        function (GtkWidget $widget, int $width, int $height, int $baseline) use ($place): void {
            if (! is_null($place)) {
                $widget->getFirstChild()->sizeAllocate($place, -1);
            }
        },
    );
}

it('measures a widget by the callable, its answers written to the out-parameters', function (): void {
    $box = GtkBox::new(GtkOrientation::HORIZONTAL, 0);
    $layout = halfHighLayout();
    $box->setLayoutManager($layout);

    expect($box->getLayoutManager())->toBe($layout)
        ->and($layout)->toBeInstanceOf(GtkLayoutManager::class)
        ->and($box->getRequestMode())->toBe(GtkSizeRequestMode::HEIGHT_FOR_WIDTH)
        ->and($box->measure(GtkOrientation::HORIZONTAL, -1))->toBe(['minimum' => 10, 'natural' => 200, 'minimumBaseline' => -1, 'naturalBaseline' => -1])
        ->and($box->measure(GtkOrientation::VERTICAL, 300)['minimum'])->toBe(150)
        ->and($box->measure(GtkOrientation::VERTICAL, 80)['minimum'])->toBe(40);
});

it('leaves the request mode to GTK when it is given none', function (): void {
    $empty = GtkBox::new(GtkOrientation::HORIZONTAL, 0);
    $empty->setLayoutManager(GtkCustomLayout::new(null, function (): void {}, function (): void {}));
    expect($empty->getRequestMode())->toBe(GtkSizeRequestMode::CONSTANT_SIZE);

    // A box of its own: GTK keeps a widget's request mode once it has been asked for.
    $wrapped = GtkLabel::new('a label that wraps');
    $wrapped->setWrap(true);
    $box = GtkBox::new(GtkOrientation::HORIZONTAL, 0);
    $box->append($wrapped);
    $box->setLayoutManager(GtkCustomLayout::new(null, function (): void {}, function (): void {}));
    expect($box->getRequestMode())->toBe(GtkSizeRequestMode::HEIGHT_FOR_WIDTH);
});

it('asks again once the layout is told it changed', function (): void {
    $length = 30;
    $layout = GtkCustomLayout::new(null, function ($widget, $orientation, $forSize, int &$minimum, int &$natural) use (&$length): void {
        $minimum = $natural = $length;
    }, function (): void {});
    $box = GtkBox::new(GtkOrientation::HORIZONTAL, 0);
    $box->setLayoutManager($layout);
    expect($box->measure(GtkOrientation::HORIZONTAL, -1)['natural'])->toBe(30);

    $length = 50;
    $layout->layoutChanged();
    expect($box->measure(GtkOrientation::HORIZONTAL, -1)['natural'])->toBe(50);
});

it('brings what a callable throws out of the call that measured', function (): void {
    $box = GtkBox::new(GtkOrientation::HORIZONTAL, 0);
    $box->setLayoutManager(GtkCustomLayout::new(null, fn () => throw new DomainException('no size'), function (): void {}));

    expect(fn () => $box->measure(GtkOrientation::HORIZONTAL, -1))->toThrow(DomainException::class, 'no size');
});

it('holds its callables until the layout is gone', function (): void {
    $held = new stdClass;
    $gone = WeakReference::create($held);
    $box = GtkBox::new(GtkOrientation::HORIZONTAL, 0);
    $box->setLayoutManager(GtkCustomLayout::new(null, function () use ($held): void {}, function (): void {}));
    unset($held);
    expect($gone->get())->not->toBeNull();

    $box->setLayoutManager(null);
    expect($gone->get())->toBeNull();
});

it('takes callables only', function (): void {
    expect(fn () => GtkCustomLayout::new(null, 'no such function', function (): void {}))->toThrow(TypeError::class);
});

it('places a child where the callable allocates it, in a window', function (): void {
    $child = GtkBox::new(GtkOrientation::HORIZONTAL, 0);
    $box = GtkBox::new(GtkOrientation::HORIZONTAL, 0);
    $box->append($child);
    $box->setLayoutManager(halfHighLayout(new GdkRectangle(20, 5, 60, 30)));
    $column = GtkBox::new(GtkOrientation::VERTICAL, 0);
    $column->append($box);
    $window = GtkWindow::new();
    $window->setDefaultSize(400, 400);
    $window->setChild($column);
    $window->present();

    expect(iterateUntil(fn () => $child->getWidth() > 0))->toBeTrue()
        ->and($child->getWidth())->toBe(60)
        ->and($child->getHeight())->toBe(30)
        ->and($child->computeBounds($box, $bounds))->toBeTrue()
        ->and($bounds->origin->x)->toBe(20.0)
        ->and($bounds->origin->y)->toBe(5.0)
        ->and($box->getHeight())->toBe(intdiv($box->getWidth(), 2));

    $window->destroy();
});
