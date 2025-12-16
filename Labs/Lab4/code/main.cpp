#include <iostream>
#include "assignment.h"

int main() {
	std::cout << "Please enter the test case to run: ";
	int test_num = -1;
	std::cin >> test_num;
	if (test_num == 1) {
		std::cout << "Testing Submission::Submission / Submission::~Submission\n";
		bool* one_array = new bool[1];
		bool* two_array = new bool[3];
		one_array[0] = false;
		two_array[0] = true;
		two_array[1] = false;
		two_array[2] = true;
		Submission one(0, 0, 0, one_array, 1);
		Submission two(1, 0, 4, two_array, 3);
		std::cout << "Submission ID " << one.get_id() << " from student " << one.get_student_id() << " is scored " << one.get_score() << " with " << one.get_num_cases() << " cases.";
		std::cout << "Submission ID " << two.get_id() << " from student " << two.get_student_id() << " is scored " << two.get_score() << " with " << two.get_num_cases() << " cases.";
	} else if (test_num == 2) {
		std::cout << "Testing Config::Config / Config::~Config\n";
		std::string* one_array = new std::string[2];
		std::string* two_array = new std::string[3];
		one_array[0] = "COMP";
		one_array[1] = "2012H";
		two_array[0] = "Hollow";
		two_array[1] = "Knight";
		two_array[2] = "Silksong";
		Config one(0, one_array, 2, true);
		Config two(1, two_array, 3, false);
		std::cout << "Config ID " << one.get_id() << " with " << one.get_num_cases() << " test cases and " << one.get_num_submissions() << " submissions.\n"; 
		std::cout << "Config ID " << two.get_id() << " with " << two.get_num_cases() << " test cases and " << two.get_num_submissions() << " submissions.\n"; 
	} else if (test_num == 3) {
		std::cout << "Testing Config::get_highest_submission\n";
		std::string* one_array = new std::string[2];
		one_array[0] = "COMP";
		one_array[1] = "2012H";
		Config one(0, one_array, 2, true);
	
		Submission* one_highest = one.get_highest_submission(0);
		std::cout << "The highest submission for student 0"
			<< (one_highest == nullptr ? " is not found" : 
					" has a score of " + std::to_string(one_highest->get_score())) 
			<< ".\n";

		bool* submission_one_array = new bool[2];
		bool* submission_two_array = new bool[2];
		bool* submission_three_array = new bool[2];
		submission_one_array[0] = false;
		submission_one_array[1] = false;
		submission_two_array[0] = true;
		submission_two_array[1] = true;
		submission_three_array[0] = true;
		submission_three_array[1] = false;
		Submission* submission_one = new Submission(0, 0, 0, submission_one_array, 2);
		Submission* submission_two = new Submission(1, 0, 6, submission_two_array, 2);
		Submission* submission_three = new Submission(2, 0, 3, submission_three_array, 2);
		one.submissions = new Submission*[3];
		one.submissions[0] = submission_one;
		one.num_submissions = 1;

		one_highest = one.get_highest_submission(0);
		std::cout << "The highest submission for student 0"
			<< (one_highest == nullptr ? " is not found" : 
					" has a score of " + std::to_string(one_highest->get_score())) 
			<< ".\n";

		one.submissions[1] = submission_two;
		one.submissions[2] = submission_three;
		one.num_submissions = 3;

		one_highest = one.get_highest_submission(0);
		std::cout << "The highest submission for student 0"
			<< (one_highest == nullptr ? " is not found" : 
					" has a score of " + std::to_string(one_highest->get_score())) 
			<< ".\n";
	} else if (test_num == 4) {
		std::cout << "Testing Config::add_submission\n";
		
		std::string* one_array = new std::string[2];
		std::string* two_array = new std::string[3];
		one_array[0] = "COMP";
		one_array[1] = "2012H";
		two_array[0] = "Hollow";
		two_array[1] = "Knight";
		two_array[2] = "Silksong";
		Config one(0, one_array, 2, true);
		Config two(1, two_array, 3, false);

		one.add_submission(0, 0, "COMP 2012H-leak");
		std::cout << "The highest score for student 0 in config 1 is: " 
			<< one.get_highest_submission(0)->get_score() << ", out of " 
			<< one.get_num_submissions() << " total submissions for all students.\n";
		one.add_submission(1, 0, "COMP-leak 2012H-leak");
		one.add_submission(2, 0, "leak 2012H-leak COMP");
		std::cout << "The highest score for student 0 in config 1 is: " 
			<< one.get_highest_submission(0)->get_score() << ", out of " 
			<< one.get_num_submissions() << " total submissions for all students.\n";

		two.add_submission(3, 0, "Hollow Silk: Song-leak");
		two.add_submission(4, 1, "Hollow-leak Silksong-leak");
		two.add_submission(5, 1, "Hollow Knight: Silksong");
		std::cout << "The highest score for student 0 in config 2 is: " 
			<< two.get_highest_submission(0)->get_score() << ", out of " 
			<< two.get_num_submissions() << " total submissions for all students.\n";
		std::cout << "The highest score for student 1 in config 2 is: " 
			<< two.get_highest_submission(1)->get_score() << ", out of "
			<< two.get_num_submissions() << " total submissions for all students.\n";
	} else if (test_num == 5) {
		std::cout << "Testing Config::get_most_errored_case\n";
		
		std::string* one_array = new std::string[2];
		std::string* two_array = new std::string[3];
		one_array[0] = "COMP";
		one_array[1] = "2012H";
		two_array[0] = "Hollow";
		two_array[1] = "Knight";
		two_array[2] = "Silksong";
		Config one(0, one_array, 2, true);
		Config two(1, two_array, 3, false);

		one.add_submission(0, 0, "Silksong");
		one.add_submission(1, 0, "CENG 2012");
		one.add_submission(2, 0, "BIEN 2012H");
		std::cout << "The most errored test case for config 1 is: " << one.get_most_errored_case() << ".\n";

		two.add_submission(3, 0, "Hollow Song: Silknight");
		two.add_submission(4, 0, "Hollow Knight: Zoteboat");
		two.add_submission(5, 1, "Hallow Knight: Silksung");
		two.add_submission(6, 1, "Hollow Knight: Silksang");
		two.add_submission(7, 2, "Silksong");
		std::cout << "The most errored test case for config 2 is: " << two.get_most_errored_case() << ".\n";
	} else if (test_num == 6) {
		std::cout << "Testing Assignment::Assignment / Assignment::~Assignment\n";
		
		std::string* one_array = new std::string[2];
		one_array[0] = "COMP";
		one_array[1] = "2012H";
		Config one(0, one_array, 2, true);

		Assignment assignment_one("A Date-Time Library", "2025-09-25T23:59:59");
		Assignment assignment_two(&one);

		std::cout << "Assignment 1: " << assignment_one.get_name() << ", due " << assignment_one.get_due_date() << "\n";
		std::cout << "Assignment 2: " << assignment_two.get_name() << ", due " << assignment_two.get_due_date() << "\n";
	} else if (test_num == 7) {
		std::cout << "Testing Assignment::get_config_at / Assignment::add_config / Assignment::delete_config\n";
		std::string* one_array = new std::string[2];
		std::string* two_array = new std::string[3];
		std::string* three_array = new std::string[1];
		std::string* four_array = new std::string[4];
		std::string* five_array = new std::string[2];

		one_array[0] = "COMP";
		one_array[1] = "2012H";
		two_array[0] = "Hollow";
		two_array[1] = "Knight";
		two_array[2] = "Silksong";
		three_array[0] = "Object-Oriented";
		four_array[0] = "COMP";
		four_array[1] = "1023";
		four_array[2] = "Python";
		four_array[3] = "Programming";
		five_array[0] = "Civ";
		five_array[1] = "VI";

		Config config_one(0, one_array, 2, true);
		Config config_two(1, two_array, 3, false);
		Config config_three(2, three_array, 1, false);
		Config config_four(3, four_array, 4, true);
		Config config_five(4, five_array, 5, false);

		Assignment assignment_one("Online Flight Booking System", "2025-10-16T23:59:59");
		Assignment assignment_two(&config_one);

		Config* assignment_one_first = assignment_one.get_config_at(0);
		Config* assignment_two_first = assignment_two.get_config_at(0);
		std::cout << "Config 0 of assignment 1 is " << 
			(assignment_one_first == nullptr ? "not found" : 
			 "found and has " + std::to_string(assignment_one_first->get_num_cases()) + " test cases") 
			<< ".\n";
		std::cout << "Config 0 of assignment 2 is " << 
			(assignment_two_first == nullptr ? "not found" : 
			 "found and has " + std::to_string(assignment_two_first->get_num_cases()) + " test cases") 
			<< ".\n";

		assignment_one.add_config(&config_one);
		assignment_one.add_config(&config_three);
		assignment_two.add_config(&config_three);
		assignment_one.add_config(&config_four);
		assignment_one.add_config(&config_five);
		
		Config* assignment_one_fourth = assignment_one.get_config_at(3);
		Config* assignment_two_fourth = assignment_two.get_config_at(3);
		std::cout << "Config 3 of assignment 1 is " << 
			(assignment_one_fourth == nullptr ? "not found" : 
			 "found and has " + std::to_string(assignment_one_fourth->get_num_cases()) + " test cases") 
			<< ".\n";
		std::cout << "Config 3 of assignment 2 is " << 
			(assignment_two_fourth == nullptr ? "not found" : 
			 "found and has " + std::to_string(assignment_two_fourth->get_num_cases()) + " test cases") 
			<< ".\n";

		assignment_one.delete_config(0);
		assignment_two.delete_config(4);
		
		assignment_one_first = assignment_one.get_config_at(0);
		assignment_two_first = assignment_two.get_config_at(0);
		std::cout << "Config 0 of assignment 1 is " << 
			(assignment_one_first == nullptr ? "not found" : 
			 "found and has " + std::to_string(assignment_one_first->get_num_cases()) + " test cases") 
			<< ".\n";
		std::cout << "Config 0 of assignment 2 is " << 
			(assignment_two_first == nullptr ? "not found" : 
			 "found and has " + std::to_string(assignment_two_first->get_num_cases()) + " test cases") 
			<< ".\n";
	} else if (test_num == 8) {
		std::cout << "Testing Assignment::get_num_configs\n";
		
		std::string* one_array = new std::string[2];
		std::string* two_array = new std::string[3];
		std::string* three_array = new std::string[1];
		std::string* four_array = new std::string[4];
		std::string* five_array = new std::string[2];

		one_array[0] = "COMP";
		one_array[1] = "2012H";
		two_array[0] = "Hollow";
		two_array[1] = "Knight";
		two_array[2] = "Silksong";
		three_array[0] = "Object-Oriented";
		four_array[0] = "COMP";
		four_array[1] = "1023";
		four_array[2] = "Python";
		four_array[3] = "Programming";
		five_array[0] = "Civ";
		five_array[1] = "VI";

		Config config_one(0, one_array, 2, true);
		Config config_two(1, two_array, 3, false);
		Config config_three(2, three_array, 1, false);
		Config config_four(3, four_array, 4, true);
		Config config_five(4, five_array, 5, false);

		Assignment assignment_one("Online Flight Booking System", "2025-10-16T23:59:59");
		Assignment assignment_two(&config_one);

		std::cout << "Assignment 1 has " << assignment_one.get_num_configs() << " configs.\n";
		std::cout << "Assignment 2 has " << assignment_two.get_num_configs() << " configs.\n";
		
		assignment_one.add_config(&config_one);
		assignment_one.add_config(&config_three);
		assignment_two.add_config(&config_three);
		assignment_one.add_config(&config_four);
		assignment_one.add_config(&config_five);
		
		std::cout << "Assignment 1 has " << assignment_one.get_num_configs() << " configs.\n";
		std::cout << "Assignment 2 has " << assignment_two.get_num_configs() << " configs.\n";
		
		assignment_one.delete_config(0);
		assignment_two.delete_config(4);
		
		std::cout << "Assignment 1 has " << assignment_one.get_num_configs() << " configs.\n";
		std::cout << "Assignment 2 has " << assignment_two.get_num_configs() << " configs.\n";
	} else if (test_num == 9) {
		std::cout << "Testing Assignment::get_average_score\n";
		
		std::string* one_array = new std::string[2];
		std::string* two_array = new std::string[3];
		one_array[0] = "COMP";
		one_array[1] = "2012H";
		two_array[0] = "Hollow";
		two_array[1] = "Knight";
		two_array[2] = "Silksong";
		Config one(0, one_array, 2, true);
		Config two(1, two_array, 3, false);

		one.add_submission(0, 0, "Silksong");
		one.add_submission(1, 0, "CENG 2012");
		one.add_submission(2, 0, "BIEN 2012H");

		two.add_submission(3, 0, "Hollow Song: Silknight");
		two.add_submission(4, 0, "Hollow Knight: Zoteboat");
		two.add_submission(5, 1, "Hallow Knight: Silksung");
		two.add_submission(6, 1, "Hollow Knight: Silksang");
		two.add_submission(7, 2, "Silksong");

		Assignment assignment("Copper Assignment Submission System", "2025-10-09T23:59:59");
		assignment.add_config(&one);
		assignment.add_config(&two);

		std::cout << "The average score of the assignment is " << assignment.get_average_score() << ".\n";
		assignment.delete_config(0);
		std::cout << "The average score of the assignment is " << assignment.get_average_score() << ".\n";
	} else if (test_num == 10) {
		std::cout << "Testing Assignment::get_score_of\n";
		
		std::string* one_array = new std::string[2];
		std::string* two_array = new std::string[3];
		one_array[0] = "COMP";
		one_array[1] = "2012H";
		two_array[0] = "Hollow";
		two_array[1] = "Knight";
		two_array[2] = "Silksong";
		Config one(0, one_array, 2, true);
		Config two(1, two_array, 3, false);

		one.add_submission(0, 0, "Silksong");
		one.add_submission(1, 0, "CENG 2012");
		one.add_submission(2, 0, "BIEN 2012H");

		two.add_submission(3, 0, "Hollow Song: Silknight");
		two.add_submission(4, 0, "Hollow Knight: Zoteboat");
		two.add_submission(5, 1, "Hallow Knight: Silksung");
		two.add_submission(6, 1, "Hollow Knight: Silksang");
		two.add_submission(7, 2, "Silksong");

		Assignment assignment("Copper Assignment Submission System", "2025-10-09T23:59:59");
		assignment.add_config(&one);
		assignment.add_config(&two);

		std::cout << "The score of student 0 is " << assignment.get_score_of(0) << ".\n";
		std::cout << "The score of student 2 is " << assignment.get_score_of(2) << ".\n";
	}
	return 0;
}
