#include "assignment.h"

const std::string& Assignment::get_name() const {
	return this->name;
}

const std::string& Assignment::get_due_date() const {
	return this->due_date;
}

// Write your code here!

Assignment::Assignment(const std::string& name, const std::string& due_date):
	head(nullptr),
	name(name),
	due_date(due_date)
{}

Assignment::Assignment(Config* config):
	Assignment(std::to_string(config->get_id()), std::string("2038-01-19T03:14:07"))
{
	Node* newNode = new Node;
	newNode->next = nullptr;

	newNode->config = config;
	head = newNode;
}

Assignment::~Assignment(){
	Node* current = head;
	Node* toDelete = nullptr;

	while(current != nullptr){
		toDelete = current;
		current = current->next;
		delete toDelete;
	}
}

Config* Assignment::get_config_at(int index) const{
	Node* current = head;
	
	for(int i=0; current != nullptr; i++, current = current->next){
		if(i == index){
			return current->config;
		}
	}

	return nullptr;
}

void Assignment::add_config(Config* config){
	Node* newNode = new Node;
	newNode->next = nullptr;
	newNode->config = config;

	// if(head == nullptr){
	// 	head = newNode;
	// 	return;
	// }

	Node** current = &head;
	while(*current != nullptr){
		current = &((*current)->next);
	}
	*current = newNode;
}

void Assignment::delete_config(int id){
	Node** current = &head;
	Node* toDelete;

	while(*current != nullptr){
		if((*current)->config->get_id() == id){
			toDelete = *current;
			*current = (*current)->next;
			delete toDelete;
			break;
		}
		current = &((*current)->next);
	}
}

int Assignment::get_num_configs() const{
	Node* current = head;
	int num_configs = 0;

	while(current != nullptr){
		num_configs++;
		current = current->next;
	}
	return num_configs;
}

double Assignment::get_average_score() const{
	Node* current = head;
	// double score_sum = 0, num_submussions = 0;
	double average_sum = 0, num_configs = 0;
	Submission* const* submissions;

	while(current != nullptr){
		double score_tmp = 0, num_submussions = 0;
		submissions = current->config->get_submissions();

		for(int i=0; i<current->config->get_num_submissions(); i++){
			// if(submissions[i]->get_score() < 0) continue;

			score_tmp += submissions[i]->get_score();
			num_submussions++;
		}

		// num_submussions += current->config->get_num_submissions();
		if(num_submussions != 0){
			average_sum += score_tmp / num_submussions;
			// num_configs++;
		}
		num_configs++;
		current = current->next;
	}

	if(num_configs == 0) return 0;
	return average_sum / num_configs;
}

int Assignment::get_score_of(int student_id) const{
	int score = -1, tmpScore;
	Node* current = head;
	Submission* tmpSubmission;

	while(current != nullptr){
		tmpSubmission = current->config->get_highest_submission(student_id);

		if(tmpSubmission == nullptr) tmpScore = -1;
		else tmpScore = tmpSubmission->get_score();

		if(score < tmpScore) score = tmpScore;

		current = current->next;
	}

	return score;
}