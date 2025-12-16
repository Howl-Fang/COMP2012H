/**
 * @file date_time.h
 * The header file containing functions to work with dates and times.
 *
 * This header file handles three types of C-strings: date strings, time strings, and datetime strings. All of
 * these strings are formatted according to [the ISO 8601 standard](https://en.wikipedia.org/wiki/ISO_8601). Do 
 * check the link if you need more information on how each type of C-string should be formatted.
 *
 * The date string corresponds to the *extended format* date string in the ISO 8601 standard, and is formatted 
 * as follows:
 *
 * `YYYY-MM-DD`
 *
 * where `DD` represents the date, `MM` represents the month, and `YYYY` represents the year. Each of these 
 * components are separated by a hyphen (`-`). Note that you are required to pad the day and the month with 
 * zeros such that the length of the day and the month is 2, and the length of the year is 4. 
 * That is, `2024-8-2` is not a valid date string, and the correct date string should be `2024-08-02`.
 *
 * The time string again corresponds to the *extended format* date string in the ISO 8601 standard, and is 
 * formatted as follows:
 *
 * `THH:MM:SS`
 *
 * where `HH` represents hours, `MM` represents minutes, and `SS` represents seconds. The `T` in front should be 
 * included verbatim to indicate that the string is a time string. Each of the components should be separated by 
 * a colon (`:`). Again, note that you are required to pad the hours, the minutes and the seconds with zeros such 
 * that the length of each of these components are two. That is, `T3:2:1` is not a valid time string, and the 
 * correct time string should be `T03:02:01`.
 *
 * You should also note that the 24-hour format is adopted for all time strings in this assignment.
 *
 * The datetime string is simply a date string followed by a time string. The specification is as follows:
 *
 * `YYYY-MM-DDTHH:MM:SS`
 *
 * An example would be `2024-08-02T03:02:01`.
 *
 * *Validity of a date string*:
 *
 * While this should be mostly common sense, you can refer to the 
 * [Gregorian Calendar](https://en.wikipedia.org/wiki/Gregorian_calendar) for more concrete rules.
 */

/**
 * Constant array of the days of the month (remember to account for leap years if you use this)!
 */
const int MONTH_DAYS[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
/**
 * Converts a year, month and day into a formatted date according to the ISO 8601 standard.
 *
 * If the date is invalid, return `nullptr`.
 * 
 * @param year The year to construct a date from
 * @param month The month to construct a date from
 * @param day The day to construct a date from
 *
 * @return The newly dynamically allocated C-string containing the formatted date
 */
char* to_date(int year, int month, int day);

/**
 * Converts an hour, minute and second into a formatted time according to the ISO 8601 standard.
 * 
 * The C-string returned should start with the character 'T' and be in the 24-hour format.
 *
 * In the interest of simplicity, `24:00:00` is *not* a valid time.
 *
 * If the time is invalid, return `nullptr`.
 *
 * @param hour The hour to construct a time from, in the 24-hour format.
 * @param minute The minute to construct a time from
 * @param second The second to construct a time from
 *
 * @return The newly dynamically allocated C-string containing the formatted time
 */
char* to_time(int hour, int minute, int second);

/**
 * Merges a date C-string and a time C-string into a datetime C-string.
 *
 * It is assumed that both strings are valid date and time strings respectively.
 *
 * @param date The date to merge 
 * @param time The time to merge 
 * 
 * @return The newly dynamically allocated C-string containing the formatted datetime
 */
char* to_datetime(const char* date, const char* time);

/**
 * Splits a datetime C-string into its date and time components.
 *
 * @param datetime The datetime string to split 
 * @param date The split date array; dynamically allocated and returned by reference
 * @param time The split time array; dynamically allocated and returned by reference
 */
void split_date_time(const char* datetime, char*& date, char*& time);

/**
 * Compares two dates chronologically.
 * 
 * More precisely, if:
 * - `date_one` is before `date_two`, return a negative number (`<0`).
 * - `date_one` is equal to `date_two`, return 0.
 * - `date_one` is after `date_two`, return a positive number (`>0`).
 *
 * For example:
 * - `date_one = "2022-03-02"` and `date_two = "2024-01-09"`, then `compare_date(date_one, date_two)` 
 *   can return `-1` (a negative number);
 * - `date_one = "2024-02-01"` and `date_two = "2024-01-25"`, then `compare_date(date_one, date_two)` 
 *   can return `1` (a positive number); and
 * - `date_one = "2024-03-12"` and `date_two = "2024-03-12"`, then `compare_date(date_one, date_two)` 
 *   must return `0`.
 *
 * @param date_one The first date to compare
 * @param date_two The second date to compare
 *
 * @return A positive number if `date_one` is before `date_two`, a negative number if `date_one` is after `date_two`, 
 * and 0 otherwise.
 */
int compare_date(const char* date_one, const char* date_two);

/**
 * Compares two times chronologically.
 *
 * More precisely, if:
 * - `time_one` is before `time_two`, return a negative number (`<0`).
 * - `time_one` is equal to `time_two`, return 0.
 * - `time_one` is after `time_two`, return a positive number (`>0`).
 *
 * For example:
 * - `time_one = "T02:03:04"` and `time_two = "T19:23:02"`, then `compare_time(time_one, time_two)` 
 *   can return `-1` (a negative number);
 * - `time_one = "T13:23:06"` and `time_two = "T02:59:52"`, then `compare_time(time_one, time_two)` 
 *   can return `1` (a positive number); and
 * - `time_one = "T12:00:00"` and `time_two = "T12:00:00"`, then `compare_time(time_one, time_two)` 
 *   must return `0`.
 *
 * @param time_one The first time to compare
 * @param time_two The second time to compare
 *
 * @return A positive number if `time_one` is before `time_two`, a negative number if `time_one` is after `time_two`, 
 * and 0 otherwise.
 */
int compare_time(const char* time_one, const char* time_two);

/**
 * Compares two datetime strings chronologically.
 * 
 * More precisely, if:
 * - `dt_one` is before `dt_two`, return a negative number (`<0`).
 * - `dt_one` is equal to `dt_two`, return 0.
 * - `dt_one` is after `dt_two`, return a positive number (`>0`).
 *
 * For example:
 * - `dt_one = "2024-09-01T13:14:15"` and `dt_two = "2025-06-06T20:00:00"`, then `compare_datetime(dt_one, dt_two)` 
 *   can return `-1` (a negative number);
 * - `dt_one = "2024-09-01T13:14:15"` and `dt_two = "2023-06-19T16:22:55"`, then `compare_datetime(dt_one, dt_two)` 
 *   can return `1` (a positive number); and
 * - `dt_one = "2024-09-01T13:14:15"` and `dt_two = "2024-09-01T13:14:15"`, then `compare_datetime(dt_one, dt_two)` 
 *   must return `0`.
 * 
 * You can reuse previously completed functions to complete this function.
 *
 * @param dt_one The first datetime to compare
 * @param dt_two The second datetime to compare
 *
 * @return A positive number if `dt_one` is before `dt_two`, a negative number if `dt_one` is after `dt_two`, 
 * and 0 otherwise.
 */
int compare_datetime(const char* dt_one, const char* dt_two);
