<?php

/** @generate-class-entries */

/**
 * A GDateTime (immutable, reference counted; not a GObject).
 *
 * @not-serializable
 */
final class GDateTime
{
    private function __construct() {}

    /** g_date_time_new_local(); null for a date the calendar cannot represent */
    public static function newLocal(int $year, int $month, int $day, int $hour, int $minute, float $seconds): ?GDateTime {}

    public function getYear(): int {}

    public function getMonth(): int {}

    public function getDayOfMonth(): int {}

    /** Seconds since 1970; a float where a 32-bit PHP int cannot hold them (from 2038). */
    public function toUnix(): int|float {}
}
