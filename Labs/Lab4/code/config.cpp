#include "config.h"

int Config::get_id() const {
	return this->id;
}

int Config::get_num_cases() const {
	return this->num_cases;
}

// Write your code here!

Config::Config(int id, std::string* test_cases, int num_cases, bool leak_check):
	id(id),
	test_cases(test_cases),
	num_correct(new int[num_cases]),
	num_cases(num_cases),
	leak_check(leak_check),
	submissions(nullptr),
	num_submissions(0)
{
	for(int i=0; i<num_cases; i++){
		num_correct[i] = 0;
	}
}

Config::~Config(){
	for(int i=0; i<num_submissions; i++){
		delete submissions[i];
	}
	delete[] test_cases;
	delete[] submissions;
	delete[] num_correct;
}

Submission* Config::get_highest_submission(int student_id) const{
	Submission* theSubmission = nullptr;
	for(int i=0; i<num_submissions; i++){
		if(submissions[i]->get_student_id() == student_id){
			if(theSubmission == nullptr) theSubmission = submissions[i];
			if(submissions[i]->get_score() > theSubmission->get_score()) theSubmission = submissions[i];
		}
	}
	// num_correct = theSubmission->get_score();
	return theSubmission;
}

// void Config::add_submission(int submission_id, int student_id, const std::string& input){ // ????
// 	// Submission* newSubmissionSet = new Submission()[num_submissions + 1];
// 	bool* cases_passed = new bool[num_cases];
// 	int score = 0;
	
// 	std::string* newTestCases = new std::string[num_cases+1];
// 	Submission* newSubmission = new Submission();
// }

void Config::add_submission(int submission_id, int student_id, const std::string& input) {
    // Grade the submission
    bool* cases_passed = new bool[num_cases];
    int score = 0;
    
    for (int i = 0; i < num_cases; i++) {
        bool passed = input.find(test_cases[i]) != std::string::npos;
        bool leak_passed = true;
        
        if (leak_check) {
            std::string leak_check_str = test_cases[i] + "-leak";
            leak_passed = input.find(leak_check_str) != std::string::npos;
        }
        
        cases_passed[i] = passed && (!leak_check || leak_passed);
        
        if (passed) score += 2;
        if (leak_check && leak_passed) score += 1;
    }
    
    // Create new submission
    Submission* new_submission = new Submission(submission_id, student_id, score, cases_passed, num_cases);
    
    // Add to submissions array
    Submission** new_submissions = new Submission*[num_submissions + 1];
    for (int i = 0; i < num_submissions; i++) {
        new_submissions[i] = submissions[i];
    }
    new_submissions[num_submissions] = new_submission;
    
    delete[] submissions;
    submissions = new_submissions;
    num_submissions++;
    
    // Update num_correct array if this is the highest score for the student
    Submission* highest = get_highest_submission(student_id);
    if (highest == new_submission) {
        for (int i = 0; i < num_cases; i++) {
            if (highest->is_case_correct(i)) {
                num_correct[i]++;
            } else {
                // Check if this case was previously correct in older submissions
                bool was_correct = false;
                for (int j = 0; j < num_submissions; j++) {
                    if (submissions[j]->get_student_id() == student_id && 
                        submissions[j] != highest && 
                        submissions[j]->is_case_correct(i)) {
                        was_correct = true;
                        break;
                    }
                }
                if (was_correct) {
                    num_correct[i]--;
                }
            }
        }
    }
}

// void Config::add_submission(int submission_id, int student_id, const std::string& input) {
//     // Allocate new array for cases_passed
//     bool* cases_passed = new bool[num_cases];
//     for (int i = 0; i < num_cases; ++i) {
//         cases_passed[i] = false;
//     }

//     // Grade the submission
//     int score = 0;
//     for (int i = 0; i < num_cases; ++i) {
//         std::string test_case = test_cases[i];
//         bool case_passed = input.find(test_case) != std::string::npos;
//         if (leak_check) {
//             std::string leak_check_str = test_case + "-leak";
//             bool leak_passed = input.find(leak_check_str) != std::string::npos;
//             if (case_passed) score += 2;
//             if (leak_passed) score += 1;
//             cases_passed[i] = case_passed && leak_passed;
//         } else {
//             if (case_passed) {
//                 score += 2;
//                 cases_passed[i] = true;
//             }
//         }
//     }

//     // Create new submission
//     Submission* new_submission = new Submission(submission_id, student_id, score, cases_passed, num_cases);

//     // Update submissions array
//     Submission** new_submissions = new Submission*[num_submissions + 1];
//     for (int i = 0; i < num_submissions; ++i) {
//         new_submissions[i] = submissions[i];
//     }
//     new_submissions[num_submissions] = new_submission;
//     delete[] submissions;
//     submissions = new_submissions;
//     ++num_submissions;

//     // Update num_correct based on highest score
//     Submission* highest = get_highest_submission(student_id);
//     if (highest == nullptr || new_submission->get_score() > highest->get_score()) {
//         for (int i = 0; i < num_cases; ++i) {
//             if (cases_passed[i]) {
//                 num_correct[i] = 0; // Reset and recount
//                 for (int j = 0; j < num_submissions; ++j) {
//                     if (submissions[j]->get_student_id() == student_id &&
//                         submissions[j]->is_case_correct(i) &&
//                         (highest == nullptr || submissions[j]->get_score() >= highest->get_score())) {
//                         num_correct[i]++;
//                     }
//                 }
//             }
//         }
//     }

//     // Clean up cases_passed (ownership transferred to Submission)
// }

int Config::get_most_errored_case() const{
	int* errorCount = new int[num_cases];

	for(int i=0; i<num_cases; i++){
		errorCount[i] = 0;
	}

	for(int i=0; i<num_submissions; i++){
		for(int j=0; j<num_cases; j++){
			if(!submissions[i]->is_case_correct(j)) errorCount[j]++;
		}
	}

	int index = 0, count = 0;
	for(int i=0; i<num_cases; i++){
		if(errorCount[i] > count){
			count = errorCount[i];
			index = i;
		}
	}

	delete[] errorCount;
	return index;
}

Submission* const* Config::get_submissions() const{
	return submissions;
}

int Config::get_num_submissions() const{
	return num_submissions;
}