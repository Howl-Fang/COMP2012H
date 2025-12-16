#include "user.h"

User::User(const std::string& name, int id, const std::vector<std::string>& interests) :
	name(name), id(id), interests(interests) {}


json User::to_json() const {
	json j;
	j["name"] = name;
	j["id"] = id;
	std::vector<int> blocked_ids, following_ids, follower_ids, post_ids;
	for (size_t i = 0; i < blocked.size(); i++) {
		blocked_ids.push_back(blocked[i]->get_id());
	}
	for (size_t i = 0; i < following.size(); i++) {
		following_ids.push_back(following[i]->get_id());
	}
	for (size_t i = 0; i < followers.size(); i++) {
		follower_ids.push_back(followers[i]->get_id());
	}
	for (size_t i = 0; i < posts.size(); i++) {
		post_ids.push_back(posts[i]->get_id());
	}
	j["blocked"] = blocked_ids;
	j["following"] = following_ids;
	j["followers"] = follower_ids;
	j["interests"] = interests;
	j["posts"] = post_ids;
	return j;
}

int User::get_id() const {
	return id;
}

const std::string& User::get_name() const {
	return name;
}

void User::block(User* const user) {
	if (std::find(blocked.begin(), blocked.end(), user) == blocked.end()) {
		blocked.push_back(user);
	}
}

void User::unblock(User* const user) {
	std::vector<User*>::iterator it = std::find(blocked.begin(), blocked.end(), user);
	if (it != blocked.end()) {
		blocked.erase(it);
	}
}

bool User::is_blocked(User* const user) const {
	return std::find(blocked.begin(), blocked.end(), user) != blocked.end();
}

const std::vector<User*>& User::get_blocked() const {
	return blocked;
}

void User::add_follower(User* const user) {
	if (std::find(followers.begin(), followers.end(), user) == followers.end()) {
		followers.push_back(user);
	}
}

void User::remove_follower(User* const user) {
	std::vector<User*>::iterator it = std::find(followers.begin(), followers.end(), user);
	if (it != followers.end()) {
		followers.erase(it);
	}
}

bool User::is_follower(User* const user) const {
	return std::find(followers.begin(), followers.end(), user) != followers.end();
}

const std::vector<User*>& User::get_followers() const {
	return followers;
}

void User::follow(User* const user) {
	if (std::find(following.begin(), following.end(), user) == following.end()) {
		following.push_back(user);
	}
}

void User::unfollow(User* const user) {
	std::vector<User*>::iterator it = std::find(following.begin(), following.end(), user);
	if (it != following.end()) {
		following.erase(it);
	}
}

bool User::is_following(User* const user) const {
	return std::find(following.begin(), following.end(), user) != following.end();
}

const std::vector<User*>& User::get_following() const {
	return following;
}

const std::vector<std::string>& User::get_interests() const {
	return interests;
}

void User::add_post(Post* const post) {
	if (std::find(posts.begin(), posts.end(), post) == posts.end()) {
		posts.push_back(post);
	}
}

void User::remove_post(Post* const post) {
	std::vector<Post*>::iterator it = std::find(posts.begin(), posts.end(), post);
	if (it != posts.end()) {
		posts.erase(it);
	}

}

const std::vector<Post*>& User::get_posts() const {
	return posts;
}

// Write your code here!


double User::compute_popularity_from_posts() const{
	double popularity = 0;
	for(Post* post_item : posts){
		popularity += post_item->compute_base_popularity();
	}

	return popularity;
}

double User::compute_total_popularity() const{
	double total_popularity = 0, total_followers = 0;
	// int total_followers = 0;

	// if(followers.size() == 0) total_popularity = 1;
	for(User* follower_item : followers){
		// if(follower_item == this) continue; // avoid infinite loop caused by self-following
		total_popularity += follower_item->get_followers().size() *
		follower_item->compute_popularity_from_posts();
		// printf("%f", total_popularity);
		total_followers += follower_item->get_followers().size();
		// follower_item->compute_popularity_from_posts() /
		// followers.size(); 
	}
	// total_popularity /= followers.size();
	// if(total_followers == 0) total_popularity = 1;
	// if(total_followers == 0){
	// 	total_followers = 1;
	// }
	// else total_popularity /= total_followers;
	// if(total_popularity > 1e-10){
	// 	if(total_followers == 0) total_followers = 1;
	// 	total_popularity /= total_followers;
	// }
	if(followers.size() > 0){
		if(total_followers == 0) total_popularity = 1;
		else total_popularity /= total_followers;
	}else total_popularity = 0;

	total_popularity += compute_popularity_from_posts();

	return total_popularity;
}