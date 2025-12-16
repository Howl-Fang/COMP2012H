#include <cstring>
#include "restaurant.h"

// Write your code here!

void initialize_restaurant(Restaurant* restaurant, int id, const char* name, const char* address){
     restaurant->num_reviews = 0;
     restaurant->reviews = nullptr;
     restaurant->id = id;

     restaurant->name = new char[strlen(name) + 1];
     strcpy(restaurant->name, name);
     restaurant->address = new char[strlen(address) + 1];
     strcpy(restaurant->address, address);
}

void cleanup_restaurant(Restaurant* restaurant){
     // for(int i=0; i<restaurant->num_reviews; i++){
     //      delete[] restaurant->reviews[i];
     // }
     delete[] restaurant->reviews;

     delete[] restaurant->name;
     delete[] restaurant->address;
}

void add_review(Restaurant* restaurant, Review* review){
     Review** newReview = new Review*[restaurant->num_reviews + 1];

     int i;
     for(i=0; i<restaurant->num_reviews; i++){
          newReview[i] = restaurant->reviews[i];
     }
     newReview[i] = review; // doubt on this: whether to copy

     delete[] restaurant->reviews;
     restaurant->reviews = newReview;
     restaurant->num_reviews++;
}

double get_average_rating(const Restaurant* restaurant){
     if(restaurant->num_reviews == 0) return 0.;
     int i;
     double aveRating = 0;
     for(i=0; i<restaurant->num_reviews; i++){
          aveRating += restaurant->reviews[i]->rating;
     }
     aveRating /= restaurant->num_reviews;
     return aveRating;
}

void merge_branch_reviews(Restaurant* main, const Restaurant* branch){
     // if(main->id != branch->id) return; // check if identical
     int i, NumberReviews;
     NumberReviews = main->num_reviews + branch->num_reviews;
     Review** newReview = new Review*[main->num_reviews + branch->num_reviews];

     for(i=0; i<main->num_reviews; i++){
          newReview[i] = main->reviews[i];
     }
     for(i=0; i<branch->num_reviews; i++){
          newReview[i+main->num_reviews] = branch->reviews[i];
     }
     delete[] main->reviews;
     // delete[] branch->reviews;

     main->reviews = newReview;
     main->num_reviews = NumberReviews;
}

// void get_meal_type_distribution(Restaurant* restaurant,
//                                 MealType*& meal_types, int*& meal_frequency, int& num_types){
//      num_types = restaurant->num_reviews;
//      meal_types = new MealType[num_types];
//      meal_frequency = new int[num_types];

//      for(int i=0; i<num_types; i++){
//           meal_types[i] = restaurant->reviews[i]->meal_type;

//           switch(meal_types[i]){
//                case MealType::BREAKFAST: meal_frequency[0]++;
//                case MealType::LUNCH: meal_frequency[1]++;
//                case MealType::DINNER: meal_frequency[2]++;
//                case MealType::OTHERS: meal_frequency[3]++;
//           }
//      }
// }

void get_meal_type_distribution(Restaurant* restaurant,
                                MealType*& meal_types, int*& meal_frequency, int& num_types) {
     num_types = 0;
     meal_types = nullptr;
     meal_frequency = nullptr;
     bool found;
     
     for (int i = 0; i < restaurant->num_reviews; i++) {
          MealType current_meal = restaurant->reviews[i]->meal_type;
          found = 0;

          int j;

          for (j = 0; j < num_types; j++) {
               if (meal_types[j] == current_meal) {
                    meal_frequency[j]++;
                    found = 1;
                    break;
               }
          }

          if (!found) {
               MealType* new_meal_types = new MealType[num_types + 1];
               int* new_meal_frequency = new int[num_types + 1];

               for (j = 0; j < num_types; j++) {
                    new_meal_types[j] = meal_types[j];
                    new_meal_frequency[j] = meal_frequency[j];
               }

               new_meal_types[num_types] = current_meal;
               new_meal_frequency[num_types] = 1;

               delete[] meal_types;
               delete[] meal_frequency;

               meal_types = new_meal_types;
               meal_frequency = new_meal_frequency;
               num_types++;
          }
     }
}