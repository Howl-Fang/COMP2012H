#include <iostream>
#include "restaurant.h"

void print_enum(MealType type) {
	switch (type) {
		case BREAKFAST: std::cout << "Breakfast: "; break;
		case LUNCH: std::cout << "Lunch: "; break;
		case DINNER: std::cout << "Dinner: "; break;
		case OTHERS: std::cout << "Others: "; break;
	}
}

int main() {
	std::cout << "Please input the test case to run: ";
	int test_num;
	std::cin >> test_num;
	if (test_num == 1) {
		std::cout << "Testing initialize_review / cleanup_review\n";
		Review* one = new Review;
		Review* two = new Review;
		initialize_review(one, 3.0, MealType::BREAKFAST, "The food is good, but a bit pricy.");
		initialize_review(two, 1.0, MealType::DINNER, "Even worse than cold fries.");
		std::cout << "The ratings are " << one->rating << " and " << two->rating << ".\n";
		std::cout << "The texts are " << one->text << " and " << two->text << ".\n";
		std::cout << "The meal types are " << one->meal_type << " and " << two->meal_type << ".\n";
		cleanup_review(one);
		cleanup_review(two);
		delete one;
		delete two;
	} else if (test_num == 2) {
		std::cout << "Testing add_comment\n";
		Review* one = new Review;
		Review* two = new Review;
		initialize_review(one, 3.0, MealType::BREAKFAST, "The food is good, but a bit pricy.");
		initialize_review(two, 1.0, MealType::DINNER, "Even worse than cold fries.");
		add_comment(one, "Kind of overrated?");
		add_comment(one, "Quality makes up for the high price tag. Worth every penny!");
		add_comment(one, "Is this where to post questions for Lab 2?");
		std::cout << "The number of comments are " << one->num_comments << " and " << two->num_comments << ".\n";
		std::cout << "Printing commments of review one:\n";
		for (int i = 0; i < one->num_comments; i++) {
			std::cout << one->comments[i] << "\n";
		}
		std::cout << "Printing comments of review two:\n";
		for (int i = 0; i < two->num_comments; i++) {
			std::cout << two->comments[i] << "\n";
		}
		cleanup_review(one);
		cleanup_review(two);
		delete one;
		delete two;
	} else if (test_num == 3) {
		std::cout << "Testing initialize_restaurant / cleanup_restaurant\n";
		Restaurant* restOne = new Restaurant;
		Restaurant* restTwo = new Restaurant;
		initialize_restaurant(restOne, 0, "Via Tokyo", "Shop 1A-1B, 102-126 Leighton Road, Causeway Bay, Hong Kong");
		initialize_restaurant(restTwo, 1, "Gold Rice Bowl", "HKUST, Clear Water Bay, Kowloon, Hong Kong");
		std::cout << "Restaurant IDs are " << restOne->id << " and " << restTwo->id << ".\n";
		std::cout << "Restaurant names are " << restOne->name << " and " << restTwo->name << ".\n";
		std::cout << "Restaurant addresses are " << restOne->address << " and " << restTwo->address << ".\n";
		cleanup_restaurant(restOne);
		cleanup_restaurant(restTwo);
		delete restOne;
		delete restTwo;
	} else if (test_num == 4) {
		std::cout << "Testing add_review & get_average_rating\n";
		Restaurant* restOne = new Restaurant;
		Restaurant* restTwo = new Restaurant;
		initialize_restaurant(restOne, 0, "Via Tokyo", "Shop 1A-1B, 102-126 Leighton Road, Causeway Bay, Hong Kong");
		initialize_restaurant(restTwo, 1, "Gold Rice Bowl", "HKUST, Clear Water Bay, Kowloon, Hong Kong");
		Review* reviewOne = new Review;
		Review* reviewTwo = new Review;
		initialize_review(reviewOne, 4.5, MealType::OTHERS, "Great green tea ice-cream!");
		initialize_review(reviewTwo, 4.0, MealType::OTHERS, "Good desserts, but some of the teas are steeped in water which is too hot.");
		add_review(restOne, reviewOne);
		add_review(restOne, reviewTwo);
		std::cout << "The average review score is " << get_average_rating(restOne) << " and " << get_average_rating(restTwo) << ".\n";
		cleanup_review(reviewOne);
		cleanup_review(reviewTwo);
		cleanup_restaurant(restOne);
		cleanup_restaurant(restTwo);
		delete reviewOne;
		delete reviewTwo;
		delete restOne;
		delete restTwo;
	} else if (test_num == 5) {
		std::cout << "Testing merge_branch_reviews\n";
		Restaurant* main = new Restaurant;
		Restaurant* branchOne = new Restaurant;
		Restaurant* branchTwo = new Restaurant;
		initialize_restaurant(main, 0, "Fish & Chick", "Shop 6, 25 New Praya, Kennedy Town, Hong Kong");		
		initialize_restaurant(branchOne, 1, "Fish & Chick", "Shop F, 27 Hiller Street, Sheung Wan, Hong Kong");
		initialize_restaurant(branchTwo, 2, "Fish & Chick", "Shop G23B, Moneterey Place, 23 Tong Chun Street, TKO, Hong Kong");
		Review* reviewOne = new Review;
		Review* reviewTwo = new Review;
		Review* reviewThree = new Review;
		Review* reviewFour = new Review;
		initialize_review(reviewOne, 3.5, MealType::LUNCH, "Chicken was tender, but service was below average.");
		initialize_review(reviewTwo, 4.5, MealType::DINNER, "Great fish and chips, with a wide variety of local fish choices!");
		initialize_review(reviewThree, 4.0, MealType::DINNER, "The service is far better than the Kennedy Town location, and the chicken is as filling as ever.");
		initialize_review(reviewFour, 4.0, MealType::DINNER, "Yet another great location to have roasted chicken or fish and chips.");
		add_review(main, reviewOne);
		add_review(main, reviewTwo);
		add_review(branchOne, reviewThree);
		add_review(branchTwo, reviewFour);
		merge_branch_reviews(main, branchOne);
		merge_branch_reviews(main, branchTwo);
		std::cout << "The main restaurant and the branches now have " << main->num_reviews << ", " << branchOne->num_reviews << " and " << branchTwo->num_reviews << " reviews.\n";  
		cleanup_review(reviewOne);
		cleanup_review(reviewTwo);
		cleanup_review(reviewThree);
		cleanup_review(reviewFour);
		cleanup_restaurant(main);
		cleanup_restaurant(branchOne);
		cleanup_restaurant(branchTwo);
		delete reviewOne;
		delete reviewTwo;
		delete reviewThree;
		delete reviewFour;
		delete main;
		delete branchOne;
		delete branchTwo;
	} else if (test_num == 6) {
		std::cout << "Testing get_meal_type_distribution\n";
		Restaurant* restaurant = new Restaurant;
		initialize_restaurant(restaurant, 0, "Fairwood", "15 Pui Shing Road, Hang Hau, Hong Kong");
		Review* reviewOne = new Review;
		Review* reviewTwo = new Review;
		Review* reviewThree = new Review;
		Review* reviewFour = new Review;
		Review* reviewFive = new Review;
		initialize_review(reviewOne, 4.0, MealType::BREAKFAST, "Nice macaroni with ham.");
		initialize_review(reviewTwo, 3.0, MealType::DINNER, "The dishes were cheap but not very appealing.");
		initialize_review(reviewThree, 2.5, MealType::OTHERS, "The fried chicken leg was far too oily.");
		initialize_review(reviewFour, 4.5, MealType::DINNER, "Cheap and filling, what more can you ask for?");
		initialize_review(reviewFive, 3.5, MealType::OTHERS, "So-so french toast.");
		add_review(restaurant, reviewOne);
		add_review(restaurant, reviewTwo);
		add_review(restaurant, reviewThree);
		add_review(restaurant, reviewFour);
		add_review(restaurant, reviewFive);
		MealType* types;
		int* freq;
		int num_types;
		get_meal_type_distribution(restaurant, types, freq, num_types);
		std::cout << "There are " << num_types << " types of reviews on this restaurant. The following meal types are recorded:\n";
		for (int i = 0; i < num_types; i++) {
			print_enum(types[i]);
			std::cout << freq[i] << "\n";
		}
		delete[] types;
		delete[] freq;
		cleanup_review(reviewOne);
		cleanup_review(reviewTwo);
		cleanup_review(reviewThree);
		cleanup_review(reviewFour);
		cleanup_review(reviewFive);
		cleanup_restaurant(restaurant);
		delete reviewOne;
		delete reviewTwo;
		delete reviewThree;
		delete reviewFour;
		delete reviewFive;
		delete restaurant;
	}
	return 0;
}
