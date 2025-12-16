/**
 * @file utils.h
 *
 * Header file for common utilities that might be useful during the assignment.
 */

/**
 * Checks if a year is a leap year.
 *
 * @param year The year to check
 *
 * @return True if the given year is a leap year; false otherwise.
 */
bool is_leap(int year);

/**
 * Gets the length of the input C-string, *excluding* the `\0` character.
 *
 * @param ptr The C-string pointer to get the length of
 *
 * @return The length of the input
 */
int get_strlen(const char* ptr);

/**
 * Concatenates two C-strings together in sequence.
 *
 * For example, `concat("Desmond is a ", "good guy")` should return `"Desmond is a good guy"`.
 *
 * @param one The first string to concatenate
 * @param two The second string to concatenate
 *
 * @return A newly dynamically allocated C-string containing the joined strings
 */
char* concat(const char* one, const char* two);

/**
 * Length of a date string without `'\0'`. Provided.
 */
const int DATE_STRLEN = 10;
/**
 * Length of a time string without `'\0'`. Provided.
 */
const int TIME_STRLEN = 9;

int power10(int ind);
