<?php

declare(strict_types=1);

beforeEach(fn () => testApplication());

it('gives back the PHP object already boxing an address', function (): void {
    $label = GtkLabel::new('kept');

    expect(GObject::fromPointer($label->pointer()))->toBe($label);
});

it('boxes an address PHP no longer holds as the class its GType maps to', function (): void {
    $box = GtkBox::new(GtkOrientation::VERTICAL, 0);
    $label = GtkLabel::new('held by the box');
    $box->append($label);
    $pointer = $label->pointer();
    unset($label);

    $again = GObject::fromPointer($pointer);

    expect($again)->toBeInstanceOf(GtkLabel::class)
        ->and($again->getText())->toBe('held by the box')
        ->and($box->getFirstChild())->toBe($again);
});

it('gives null for address 0', function (): void {
    expect(GObject::fromPointer(0))->toBeNull();
});

