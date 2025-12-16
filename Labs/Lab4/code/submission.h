#include <string>

/**
 * Class representing a (graded) submission from a student. Does not retain the original inputs.
 *
 * The class stores the submission ID, the student ID, the score, the test cases passed and the 
 * number of test cases. The `cases_passed` dynamic array is set to `true` for all test cases passed,
 * and `false` otherwise.
 */
class Submission {
	private:
		int id;
		int student_id;
		int score;
		bool* cases_passed;
		int num_cases;
	public:
		/**
		 * Constructs a Submission with the given inputs.
		 * After calling this constructor, the `cases_passed` array is owned by this Submission.
		 *
		 * @param id The submission ID to use
		 * @param student_id The student ID to use
		 * @param score The score to store
		 * @param cases_passed A dynamic array of `bool` values representing whether a case is passed
		 * @param num_cases The number of test cases for this submission
		 */
		Submission(int id, int student_id, int score, bool* cases_passed, int num_cases);
		/**
		 * Destructs this submission. You should free all owned memory.
		 */
		~Submission();
		/**
		 * Gets the submission ID of this submission.
		 *
		 * @return The submission ID of this submission
		 */
		int get_id() const;
		/**
		 * Gets the student ID of this submission.
		 *
		 * @return The student ID of this submission
		 */
		int get_student_id() const;
		/**
		 * Gets the score of this submission.
		 *
		 * @return The score of this submission
		 */
		int get_score() const;
		/**
		 * Checks if the test case at the given index is correct. 
		 * If the test case does not exist, return `false`.
		 *
		 * @return True if the case at the given index has passed; false otherwise
		 */
		bool is_case_correct(int idx) const;
		/**
		 * Gets the number of test cases in this submission.
		 *
		 * @return The number of test cases of this submission
		 */
		int get_num_cases() const;
};
