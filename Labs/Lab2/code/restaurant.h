/**
 * @file restaurant.h
 *
 * This file contains functions which work with restaurant objects.
 */

#include "review.h"

/**
 * Struct representing a restaurant.
 *
 * Contains a unique ID, a name, an address, and an array of reviews.
 */
struct Restaurant {
	/**
	 * The ID of the restaurant on the platform. Must be unique.
	 */
	int id;
	/**
	 * The name of the restaurant.
	 */
	char* name;
	/**
	 * The address of the restaurant.
	 */
	char* address;
	/**
	 * A dynamically allocated array of pointers to reviews.
	 * Should grow dynamically as reviews are added.
	 */
	Review** reviews;
	/**
	 * The number of reviews. Should be initialized to zero.
	 */
	int num_reviews;
};

/**
 * Initializes a dynamically allocated Restaurant object.
 *
 * You should zero-initialize `num_reviews` and set `reviews` to `nullptr`.
 *
 * @param restaurant The restaurant to initialize
 * @param id The ID to set 
 * @param name The C-string of the name of the restaurant
 * @param address The C-string of the address of the restaurant
 */
void initialize_restaurant(Restaurant* restaurant, int id, const char* name, const char* address);

/**
 * Frees any dynamically allocated memory held by the Restaurant object.
 * 
 * You should write your code such that there is no double delete.
 *
 * You should no longer use the restaurant object after cleanup.
 *
 * @param restaurant The Restaurant object to clean up
 */
void cleanup_restaurant(Restaurant* restaurant);

/**
 * Adds a review to this restaurant.
 * 
 * Remember to update `reviews` and `num_reviews` accordingly (similar to `comments` in Review objects).
 *
 * @param restaurant The restaurant to add the review to
 * @param review The review to add to the restaurant
 */
void add_review(Restaurant* restaurant, Review* review);

/**
 * Gets the average rating of this restaurant across all reviews.
 *
 * @param restaurant The restaurant to get the average rating for
 *
 * @return The computed average across all reviews
 */
double get_average_rating(const Restaurant* restaurant);

/**
 * Merges the reviews of a main restaurant and its branch.
 *
 * You should update the main restaurant to include all reviews of the branch.
 *
 * Do not modify the branch restaurant.
 *
 * @param main The main restaurant to add the branch reviews to
 * @param branch The branch restaurant to add
 */
void merge_branch_reviews(Restaurant* main, const Restaurant* branch);

/**
 * Counts the reviews that are of a specific meal type.
 *
 * You should return two arrays by reference: the `meal_types` array holds the types of meals found in every 
 * review of this restaurant, and the `meal_frequency` array holds the corresponding number of reviews with
 * the given meal type. You should return the meal types in insertion order of the reviews.
 *
 * Do not include meal types with no corresponding occurrences.
 *
 * @param restaurant The restaurant to find the meal type distribution for 
 * @param meal_types The meal types present in all reviews of this restaurant; returned by reference
 * @param meal_frequency The number of reviews with a specific meal type; 
 * 		  should correspond to the `meal_type` array by index and have the same length;
 * 		  returned by reference
 * @param num_types The length of the arrays returned; returned by reference
 */
void get_meal_type_distribution(Restaurant* restaurant, MealType*& meal_types, int*& meal_frequency, int& num_types);
