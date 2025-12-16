#include <string>
#include "submission.h"

/**
 * Class representing a Copper configuration.
 * 
 * Students can submit their "work" to a Config, and instructors can see the statistics of this Config.
 * Each test case is represented by a string. A test case is considered passed in a submission if it appears
 * in the student's input. For "leak checking", you should instead check whether the student input contains 
 * the test case string followed by "-leak". 
 *
 * The dynamic array `num_correct` stores the number of students who have successfully passed a given test case 
 * in their submission with the highest score. It is of the same length as the number of test cases, and `num_correct[i]` 
 * corresponds to `test_cases[i]`. If leak checks are enabled, you should only update `num_correct` if the leak 
 * check passes as well.
 * 
 * After "grading" a submission, you should also update the `num_correct` array if the student has achieved 
 * a higher score than before. Each entry in the `num_correct` array corresponds to a test case. 
 * The value stored in the array represents the number of students that have passed that case in their highest-scored submission.
 *
 * Each test case carries 2 marks. If enabled, each leak check case carries 1 mark.
 * 
 * For example, if the test case is "lab4" and "leak checking" is enabled, the student input should contain 
 * the string "lab4-leak" to get full marks (2 marks for containing "lab4", and 1 mark for containing "lab4-leak").
 *
 * In this lab, you can assume each config must have at least 1 test case.
 */
class Config {
	// Testing workaround, disables encapsulation for the main function.
	// While we haven't introduced the `friend` keyword yet, this enables us to access the private 
	// members of `config` for testing.
	friend int main();
	private:
		int id;
		std::string* test_cases;
		int* num_correct;
		int num_cases;
		bool leak_check;
		Submission** submissions;
		int num_submissions;
	public:
		/**
		 * Constructs a Config with the given ID, test cases, and whether this test case has leak checking.
		 *
		 * @param id The ID of the configuration
		 * @param test_cases A dynamic array of test cases. After using this constructor, the Config class 
		 *                   takes ownership of this array.
		 * @param num_cases The number of cases supplied
		 * @param leak_check Whether "leak checking" should be performed
		 */
		Config(int id, std::string* test_cases, int num_cases, bool leak_check);
		/**
		 * Destructs this Config instance. You should free all owned dynamic memory.
		 */
		~Config();

		/**
		 * Gets the ID of this configuration.
		 *
		 * @return The ID of this configuration
		 */
		int get_id() const;
		/**
		 * Gets the number of test cases.
		 *
		 * @return The number of test cases in this `Config`
		 */
		int get_num_cases() const;
		/**
		 * Gets all submissions for this config. 		 
		 * @return A const dynamic array of pointers to the submissions for this configuration
		 */
		Submission* const * get_submissions() const;
		/**
		 * Gets the total number of submissions to this configuration.
		 *
		 * @return The number of submissions to this configuration
		 */
		int get_num_submissions() const;

		/**
		 * Gets the submission with the highest score of the given student in this configuration.
		 *
		 * If a student did not submit anything to this configuration, return `nullptr`.
		 *
		 * @param student_id The student ID to filter by
		 * @return The submission with the highest score of a student; or `nullptr` if the student has not submitted anything to this config
		 */
		Submission* get_highest_submission(int student_id) const;
		/**
		 * Adds a submission to this configuration.
		 * 
		 * You should allocate a new `Submission` instance here and add them to the `submissions` array after "grading" 
		 * the student input with the method above. You are also required to update the `num_correct` array 
		 * such that it maintains an accurate count of the number of correct cases of the submission with the highest score. 
		 *
		 * @param submission_id The submission ID of the submission to add; must be unique
		 * @param student_id The student ID of the submitting student
		 * @param input The student input to be tested
		 */
		void add_submission(int submission_id, int student_id, const std::string& input);
		/**
		 * Finds the index of the test case with the least amount of correct submissions when considering only the first highest-scored 
		 * submission of a student.
		 * If there are multiple cases with the same amount of correct submissions, return the index
		 * of the test case with the lowest index.
		 *
		 * @return The index of the case
		 */
		int get_most_errored_case() const;
};
