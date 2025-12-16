#include "submission.h"

int Submission::get_id() const {
	return this->id; 
}

int Submission::get_student_id() const { 
	return this->student_id; 
}

int Submission::get_score() const { 
	return this->score; 
}

bool Submission::is_case_correct(int idx) const {
	if (idx < 0 || idx >= this->num_cases) {
		return false;
	}
	return cases_passed[idx];
}

int Submission::get_num_cases() const {
	return this->num_cases;
}


// Write your code here!

Submission::Submission(int id, int student_id, int score, bool* cases_passed, int num_cases):
	id(id),
	student_id(student_id),
	score(score),
	cases_passed(cases_passed),
	num_cases(num_cases)
{}

Submission::~Submission(){
	delete[] cases_passed;
}

// int Submission::get_id() const{
// 	return id;
// }

// int Submission::get_student_id() const{
// 	return student_id;
// }
// int Submission::get_score() const{
// 	return score;
// }
// bool Submission::is_case_correct(int idx) const{
// 	if(idx >= num_cases) return 0;
// 	return cases_passed[idx];
// }
// int Submission::get_num_cases() const{
// 	return num_cases;
// }