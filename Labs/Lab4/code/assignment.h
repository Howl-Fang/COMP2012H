#include <string>
#include "config.h"

/**
 * Class representing a Copper assignment.
 *
 * A Copper assignment consists of the name and the due date. All grading behaviour is specified by `Config` instances.
 * Internally, a Copper assignment holds `Config` instances in a linked list.
 *
 * The assignment class offers instructors with the ability to add, remove and get configs (which are ordered in
 * insertion order). They can also see the average score across all `Config` instances and the current score of a 
 * student, which is the highest score for that student among all configurations.
 */
class Assignment {
	private:
		struct Node {
			Config* config;
			Node* next;
		};
		Node* head;
		std::string name;
		std::string due_date;
	public:
		/**
		 * Constructs a new Assignment with the given name and due date.
		 * You should initialize the linked list head with `nullptr`.
		 *
		 * @param name The name of the assignment
		 * @param due_date The due date of the assignment
		 */
		Assignment(const std::string& name, const std::string& due_date);
		/**
		 * Constructs a new Assignment with the given config as the first element. 
		 *
		 * You should set the name of the assignment to the ID of the config, and the due date to `"2038-01-19T03:14:07"`.
		 *
		 * @param config The config to use
		 */
		Assignment(Config* config);
		/**
		 * Destructs this assignment. Note that the configurations are not owned by this assignment.
		 */
		~Assignment();
		
		/**
		 * Gets the name of this assignment.
		 *
		 * @return The name of this assignment
		 */
		const std::string& get_name() const;
		/**
		 * Gets the due date of this assignment.
		 *
		 * @return The due date of this assignment
		 */
		const std::string& get_due_date() const;

		/**
		 * Gets the number of configurations in this assignment.
		 *
		 * @return The number of added configurations in this assignment
		 */
		int get_num_configs() const;
		/**
		 * Gets the `Config` at the given index.
		 * If the index is out of bounds, return `nullptr`.
		 *
		 * @param index The index of the configuration to retrieve from the linked list
		 *
		 * @return A pointer to the `Config` instance at the given index, or `nullptr` 
		 *         if the index is out of bounds
		 */
		Config* get_config_at(int index) const;
		/**
		 * Adds a `Config` instance to the end of the linked list.
		 *
		 * @param config The configuration to add
		 */
		void add_config(Config* config);
		/**
		 * Deletes the configuration with the given ID.
		 * If the configuration does not exist, do nothing.
		 *
		 * @param id The ID to delete the corresponding configuration with
		 */
		void delete_config(int id);
	
		/**
		 * Gets the average score across all submissions across all configurations.
		 *
		 * @return The average score of all configurations
		 */
		double get_average_score() const;
		/**
		 * Gets the score of the student with the given student ID.
		 *
		 * The score is defined as the highest score obtained by the student
		 * across all configurations. If the student has not submitted to any 
		 * configuration, return `-1`.
		 *
		 * @param student_id The student ID to get the score for
		 * @return The highest score obtained by the student with the given ID across all configurations; or `-1`
		 *         if the student has not submitted anything yet
		 */
		int get_score_of(int student_id) const;
};
