/**
 * @file review.h
 *
 * This file contains functions which work with restaurant reviews.
 */

/**
 * An enum representing the possible types of meals that reviewers can have in the restaurant.
 */
enum MealType {
	/**
	 * The breakfast meal type.
	 */
	BREAKFAST, 
	/**
	 * The lunch meal type.
	 */
	LUNCH, 
	/**
	 * The dinner meal type.
	 */
	DINNER, 
	/**
	 * The "other" meal type. Should be chosen if the meal is not any of the types above.
	 */
	OTHERS
};

/**
 * A struct representing a user review for a restaurant.
 */
struct Review {
	/**
	 * The rating (out of 5) for this review. Cannot be negative.
	 */
	double rating;
	/**
	 * The meal type that the user purchased for this review.
	 */
	MealType meal_type;
	/**
	 * A C-string representing the text of this review.
	 */
	char* text;
	/**
	 * A dynamically allocated array of C-strings, representing the comments on this review.
	 * Should dynamically grow as comments are added.
	 */
	char** comments;
	/**
	 * The number of comments on this review. Should initially be zero.
	 */
	int num_comments;
};

/**
 * Initializes a dynamically allocated review object.
 * 
 * You should set `comments` to `nullptr`, and `num_comments` to zero.
 *
 * You are allowed to use functions from the `<cstring>` header.
 *
 * @param review The review to initialize 
 * @param rating The rating to set 
 * @param meal_type The meal type to set
 * @param text The C-string containing the text of the review
 */
void initialize_review(Review* review, double rating, MealType meal_type, const char* text);

/**
 * Frees all dynamically allocated memory in this review.
 *
 * You should not use the review object once it has been cleaned up.
 *
 * @param review The review to deallocate
 */
void cleanup_review(Review* review);

/**
 * Adds a comment on the review.
 *
 * You should allocate a new array and shallow-copy the entries before adding the new comment.
 *
 * Remember to free the old array!
 *
 * @param review The review to add the comment to
 * @param comment The C-string comment to add
 */
void add_comment(Review* review, const char* comment);
