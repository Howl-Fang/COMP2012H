#include <cstring>
#include "review.h"

// Write your code here!

void initialize_review(Review* review, double rating, MealType meal_type, const char* text){
     review->comments = nullptr;
     review->num_comments = 0;
     review->rating = rating;
     review->meal_type = meal_type;
     review->text = new char[strlen(text) + 1];
     strcpy(review->text, text);
}

void cleanup_review(Review* review){
     delete[] review->text;
     for(int i=0; i<review->num_comments; i++){
          delete[] review->comments[i];
     }
     delete[] review->comments;
}

void add_comment(Review* review, const char* comment){
     // review->num_comments++;
     // review->comments
     
     char** newComments = new char*[review->num_comments+1];
     for (int i=0; i<review->num_comments; i++){
          newComments[i] = review->comments[i];
     }

     newComments[review->num_comments] = new char[strlen(comment) + 1];
     strcpy(newComments[review->num_comments], comment);
     delete[] review->comments;

     review->comments = newComments;
     review->num_comments++;
}