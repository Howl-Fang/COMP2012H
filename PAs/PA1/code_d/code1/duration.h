/**
 * @file duration.h
 * Header file for working with durations.
 *
 * Durations are C-strings specified according to the ISO 8601 duration format. They can either be created directly by 
 * specifying the values that make up the duration, or computed between two datetime C-strings.
 *
 * A duration under the ISO 8601 standard is formatted as follows:
 * 
 * `PnYnMnDTnHnMnS`
 * 
 * where all occurences of `n` are integers and other characters are included verbatim. The character `P` denotes the
 * C-string as a duration C-string. The character `T` specifies that the characters after it should represent time 
 * instead of dates. A *component* in the context of a duration means a number followed by a character (such as 
 * `"400D"`, `"300M"` or "0S").
 *
 * For the date part (everything after `P` but before `T`):
 * - `Y` is the year designator which comes after the number of years in the duration,
 * - `M` is the month designator which comes after the number of months in the duration, and
 * - `D` is the date designator which comes after the number of days in the duration.
 *
 * For the time part (everything after `T`):
 * - `H` is the hour designator which comes after the number of hours in the duration,
 * - `M` is the minute designator which comes after the number of minutes in the duration, and
 * - `S` is the second designator which comes after the number of seconds in the duration.
 *
 * If a date or time element is missing, it must be omitted in this assignment unless the overall duration is zero. That 
 * is, the following are all invalid duration C-strings for this assignment:
 * - `P0Y0M1D` (should correctly be `P1D`);
 * - `PT0M1S` (should correctly be `PT1S`); and
 * - `P0Y1M0DT0H0M1S` (should correctly be `P1MT1S`).
 *
 * For zero durations, only one element with `0` is accepted. Hence, `P0Y0M` is not valid but `P0Y` and `P0S` are.
 *
 * Negative durations are not supported in this assignment.
 *
 * Unlike datetimes, there is no need for zero padding of any of the components.
 *
 * For more information, see [the ISO 8601 Wikipedia page](https://en.wikipedia.org/wiki/ISO_8601). 
*/

/**
 * The zero duration constant.
 */
const char* const ZERO_DURATION = "PT0S";

/**
 * The duration constant representing one day.
 */
const char* const ONE_DAY = "P1D";

/**
 * Converts the given years, months, days etc into a formatted duration C-string.
 *
 * If some of the parameters are not present in the current duration instance, pass `0`. The output should not contain
 * parameters with `0` as their value.
 *
 * For example:
 * - To represent 1 year, 4 days and 2 seconds, the return value of the function should be `"P1Y4DT2S"` and not 
 *   `"P1Y0M4DT0H0M2S"`.
 * - To represent 1 month, 2 minutes, the return value of the function should be `"P1M2M"` and not 
 *   `"P0Y1M0DT0H2M0S"`.
 *
 * For zero durations, make a copy of the `ZERO_DURATION` constant defined in this file instead.
 *
 * @param year The year(s) this duration should span
 * @param month The month(s) this duration should span
 * @param day The day(s) this duration should span
 * @param hour The hour(s) this duration should span
 * @param minute The minute(s) this duration should span
 * @param second The second(s) this duration should span
 *
 * @return A newly dynamically allocated C-string containing the formatted duration string according to the rules above
 */
char* to_duration(int year, int month, int day, int hour, int minute, int second);

/**
 * Checks if a formatted duration string has a zero duration.
 *
 * @param duration The duration string to check 
 *
 * @return True if the duration is zero, false otherwise 
 */
bool is_zero(const char* duration);

/**
 * Computes the duration between two given date times.
 *
 * Durations must be positive. It is not guaranteed that `dt_one < dt_two` chronologically.
 *
 * The duration is the difference of each component that makes up the date time. To handle negative day components (`D`) 
 * that result from straightforward subtraction, only consider the days of the month of the datetime which is 
 * chronologically before. Do not calculate the days of the months between the datetimes when trying to handle days.
 *
 * For example:
 *
 * `get_duration_between("2024-01-21T00:00:00", "2024-03-01T00:00:00")` should return `"P1M11D"`, even though there is 
 * an extra day in February (due to the leap year).
 *
 * @param dt_one The first date time to compute the duration between
 * @param dt_two The second date time to compute the duration between
 *
 * @return A newly dynamically allocated duration string
 */
char* get_duration_between(const char* dt_one, const char* dt_two);

/**
 * Converts a duration into its simplest form. 
 *
 * A simplified duration should not have any of its components exceed the following limits:
 * - The months component (M) should not exceed 12;
 * - The hours component (H) should not exceed 23;
 * - The minutes component (M) should not exceed 59; and
 * - The seconds component (S) should not exceed 59.
 *
 * If any of the components in the duration have values that exceed the limits stated above, you should add the excess 
 * values (after conversion) to the component which represents a bigger time value than this component. The year (Y) 
 * and day (D) components cannot be simplified.
 *
 * For example:
 * - `simplify_duration("P1Y33M400D")` should return `"P3Y9M400D"` (note that the day component is not simplified);
 * - `simplify_duration("P2YT300H200M400S")` should return `"P2Y12DT15H26M40S"`.
 *
 * This operation is also known as normalization.
 *
 * @param duration The duration to simplify
 *
 * @return A newly dynamically allocated duration string which has been simplified according to the rules above
 */
char* simplify_duration(const char* duration);


/**
 * Computes the component-wise sum of a datetime and a duration.
 *
 * You are *not* expected to convert the month and year components in the duration string into days before addition.
 *
 * It is possible to have a situation such as `"2006-14-68"` after adding each component in the duration to the datetime. 
 * You should first simplify all other components before simplifying the day component. (In this case, the result will be
 * `"2007-02-68"` for the previous example.)
 *
 * To simplify the day component (`'D'`), increment the month component (`'M'`) in a loop, and subtract the days in the 
 * month that has been passed until the datetime is valid. The previous example will then look like (in sequence):
 * - `"2007-02-68"`
 * - `"2007-03-40"`
 * - `"2007-04-09"` (which is what should be returned)
 *
 * @param datetime The datetime to add the given duration to 
 * @param duration The duration to add to the given datetime 
 * 
 * @return A newly dynamically allocated valid datetime string representing the computed sum
 */
char* add_duration_to(const char* datetime, const char* duration);

/**
 * Computes the component-wise difference of a datetime a duration.
 *
 * Again, you are *not* expected to convert the month and year components in the duration string into days before
 * subtraction.
 *
 * In this case, it is possible to end up with *negative* components. You should again simply all other components 
 * before simplifying the day component.
 *
 * You should ensure that the resulting datetime is valid.
 *
 * @param datetime The datetime to subtract the given duration to 
 * @param duration The duration to subtract the given datetime
 *
 * @return A newly dynamically allocated valid datetime string representing the computed difference
 */
char* subtract_duration_from(const char* datetime, const char* duration);

/**
 * Multiplies a duration by the given factor, then returns the simplified form of the duration.
 *
 * To multiply a duration, multiply each component of the duration with the given factor.
 *
 * For example:
 * - `multiply_duration("PT2H1S", 13)` should return `"P1D2H13S"`; and
 * - `multiply_duration("P2M10D", 17)` should return `"P2Y10M170D"` (since the day component cannot be simplified).
 *
 * @param duration The duration to multiply
 * @param factor The factor to multiply the duration with
 *
 * @return A newly dynamically allocated simplified duration string representing the product of the duration and the factor
 */
char* multiply_duration(const char* duration, int factor);

/**
 * Creates a dynamically allocated array containing `n` datetimes starting from the given date time. Each subsequent 
 * datetime is separated from the previous one by the given duration.
 *
 * `n` must be larger than zero. The first element in the array should be `beginning_dt`.
 *
 * This means that, in loose mathematical notation, `generate_duration_seq(dt, duration, 4)` for some datetime `dt`
 * and duration `dur` is `{dt, dt + dur, dt + dur * 2, dt + dur * 3}`.
 *
 * For example, `generate_duration_seq("2021-03-05T02:02:02", "P1YT1M", 3) = 
 * {"2021-03-05T02:02:02", "2022-03-05T02:03:02", "2023-03-05T02:04:02"}`.
 *
 * @param beginning_dt The datetime at the beginning of the sequence
 * @param duration The duration that separates each datetime in the returned array
 * @param n The number of elements to generate
 *
 * @return A dynamically allocated array of `n` datetimes separated by the given duration
 */
char** generate_duration_seq(const char* beginning_dt, const char* duration, int n);
