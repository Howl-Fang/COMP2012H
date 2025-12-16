#ifndef BOOKING_H
#define BOOKING_H
/**
 * The number of timeslots per day.
 */
const int NUM_TIMESLOTS = 12;

/**
 * The room schedule array. Each timeslot is 1 hour long, starting from 8 a.m. (index 0) to 8 p.m.
 * This array is declared `extern` (and the corresponding array is defined in `main.cpp`). 
 */
extern char* room_schedule[NUM_TIMESLOTS];

/**
 * Initializes the `room_schedule` array with `nullptr` elements.
 */
void init_schedule();
/**
 * Cleans up all dynamically allocated memory.
 */
void delete_schedule();

/**
 * Checks if the room can be booked at the given index. A room can be booked at a given timeslot if there 
 * is no name at the corresponding array index.
 *
 * @param index The array index to check availability for
 * @return True if the timeslot at the given index is free; false otherwise
 */
bool can_book(int index);
/**
 * Adds a booking with the given name at the given index. If a booking already exists, do not overwrite it 
 * and return `false`. If the index is out of range, do nothing and return `false`. Otherwise, copy the 
 * given name into the `room_schedule` array and return `true`.
 *
 * @param index The index to add the booking at
 * @param name The name to add a booking for
 * @return True if the booking is successfully added; false if there is already a booking or if the index is 
 *         out of range.
 */
bool add_booking(int index, const char* name);
/**
 * Deletes a booking at the given index. Resets the element at the index to `nullptr`.
 *
 * @param index The index at which the booking should be deleted
 */
void delete_booking(int index);
/**
 * Suggest the index of the earliest possible unoccupied timeslot for this room. Do not suggest any index 
 * which is in the `exclusions` array. If there are no possible timeslots, return `-1`.
 *
 * @param exclusions An array of indices to not return when suggesting a timeslot
 * @param num_exclusions The number of exclusions supplied by the user
 * @return The index representing the earliest possible unoccupied timeslot which is not in the provided 
 *         `exclusions` array
 */
int suggest_timeslot(int* exclusions, int num_exclusions);
#endif
