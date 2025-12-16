#include <iostream>
#include <algorithm>
#include <fstream>

#include "json.h"
using nlohmann::json;

#include "social.h"

void print_post(Post* const & post) {
	std::cout << "------------------------------------------------------------------------\n";
	post->display();
	std::cout << "------------------------------------------------------------------------\n";
}

Post* create_regular_post(User* user, int id) {
	std::string title;
	std::cout << "Please enter the title of your regular post: ";
	std::cin.ignore();
	getline(std::cin, title);

	int num_tags;
	std::vector<std::string> tags;
	std::string tag;

	std::cout << "Please enter the number of tags: ";
	std::cin >> num_tags;
	for (int i = 0; i < num_tags; i++) {
		std::cout << "Enter a 1-word tag: ";
		std::cin >> tag;
		tags.push_back(tag);
	}
	
	std::string content;
	std::cout << "Please enter the content of your regular post: ";
	std::cin.ignore();
	getline(std::cin, content);

	std::string path;
	std::cout << "Please enter a path to the media you wish to include (-1 for no media): ";
	std::cin.ignore();
	getline(std::cin, path);
	Post* post;
	if (path != "-1") {                                             
		std::ifstream in_f(path, std::ios::in | std::ios::binary);
		// wind buffer to end
		in_f.seekg(0, std::ios::end);
		int buf_size = in_f.tellg();
		// rewind buffer
		in_f.seekg(0, std::ios::beg);
		char* buf = new char[buf_size];
		in_f.read(buf, buf_size);
		
		std::vector<uint8_t> media;
		for (int i = 0; i < buf_size; i++) {
			media.push_back(static_cast<uint8_t>(buf[i]));
		}
		delete[] buf;
		in_f.close();
		post = new RegularPost(title, user, tags, id, content, media);
	} else {
		post = new RegularPost(title, user, tags, id, content);
	}
	user->add_post(post);
	return post;
}

Post* create_repost(Post* original, User* user, int id) {
	std::string title;
	std::cout << "Please enter the title of your repost: ";
	std::cin.ignore();
	getline(std::cin, title);

	int num_tags;
	std::vector<std::string> tags;
	std::string tag;

	std::cout << "Please enter the number of tags: ";
	std::cin >> num_tags;
	for (int i = 0; i < num_tags; i++) {
		std::cout << "Enter a 1-word tag: ";
		std::cin >> tag;
		tags.push_back(tag);
	}
	Post* repost = new Repost(title, user, tags, id, original);
	user->add_post(repost);
	return repost;
}

Post* create_reply_post(Post* original, User* user, int id) {
	std::string title;
	std::cout << "Please enter the title of your reply post:\n";
	std::cin.ignore();
	getline(std::cin, title);

	int num_tags;
	std::vector<std::string> tags;
	std::string tag;

	std::cout << "Please enter the number of tags: ";
	std::cin >> num_tags;
	for (int i = 0; i < num_tags; i++) {
		std::cout << "Enter a 1-word tag: ";
		std::cin >> tag;
		tags.push_back(tag);
	}

	std::string reply;
	std::cout << "Enter your reply: ";
	getline(std::cin, reply);
	Post* reply_post = new ReplyPost(title, user, tags, id, original, reply);
	user->add_post(reply_post);
	return reply_post;
}

/**
 * Class for paginating results (i.e. turning results into different pages).
 * For this UI, we display 10 elements at a time.
 */
template <typename T>
class Paginator {
	private:
		std::vector<T> vec;
		void (*print_func)(const T&);
		int cur_page;
		const int MAX_PAGE_SIZE;
	public:
		/**
		 * Constructs a Paginator with the given backing vector and printing function.
		 *
		 * @param vec The backing vector to paginate
		 * @param print_func The function used to print the elements of the vector
		 */
		Paginator(const std::vector<T>& vec, void (*print_func)(const T&)) :
			vec(vec), print_func(print_func), cur_page(0), MAX_PAGE_SIZE(10) {}
		
		/**
		 * Displays a menu, and optionally returns a result selected by the user.
		 * If no result is returned, an empty Option is provided instead
		 * (usually, this means that the user wishes to exit).
		 *
		 * @return An Option containing the value selected by the user, 
		 *         or an empty Option if the user wishes to exit.
		 */
		Option<T> display() {
			std::string opt;
			bool is_done = false;
			std::string in;
			do {
				int end = std::min((cur_page + 1) * 10, static_cast<int>(vec.size()));
				for (int i = cur_page; i < end; i++) {
					print_func(vec[i]);
				}
				std::cout << "\n";
				std::cout << (cur_page + 1) << " out of " << (vec.size() / MAX_PAGE_SIZE) + 1 << " page(s).\n";
				std::cout << "\n";
				std::cout << "[0 - 9] - Select this item\n";
				std::cout << "< - Previous Page\n";
				std::cout << "> - Next Page\n";
				std::cout << "q - Exit this menu\n";
			
				std::cout << ">> ";
				std::cin >> in;
				if (in == "<") {
					if (cur_page == 0) {
						std::cout << "This is the first page. Try again.\n";
					} else {
						cur_page--;
					}
				} else if (in == ">") {
					if (cur_page >= static_cast<int>(vec.size() / MAX_PAGE_SIZE)) {
						std::cout << "This is the last page. Try again.\n";
					} else {
						cur_page++;
					}
				} else if (in == "q") {
					is_done = true;
				} else {
					// must either be number from 0 to 9, or invalid
					if (in.length() > 1 || in[0] < '0' || in[0] > '9') {
						std::cout << "Invalid input! Try again.\n";
					} else {
						size_t idx = cur_page * MAX_PAGE_SIZE + (in[0] - '0');
						if (idx >= vec.size()) {
							std::cout << "Index out of range! Try again.\n";
						} else {
							return Option<T>(vec[idx]);
						}
					}
				}
			} while (!is_done);
			return Option<T>();
		}
};

void manage_users(SocialMedia& media, User* user) {
	int in;
	do {
		std::cout << "Please select an action:\n";
		std::cout << "0 - Exit\n";
		std::cout << "1 - View blocked users\n";
		std::cout << "2 - View following users\n";
		std::cout << "3 - View followers\n";
		std::cout << "4 - Block user\n";
		std::cout << "5 - Follow user\n";
		std::cout << "6 - Unblock user\n";
		std::cout << "7 - Unfollow user\n";
		std::cout << ">> ";
		std::cin >> in;
		if (in == 1) {
			std::cout << "The following users are blocked:\n";
			std::vector<User*> blocked = user->get_blocked();
			for (User* u : blocked) {
				std::cout << u->get_name() << "\n";
			}
		} else if (in == 2) {
			std::cout << "You are following the following users:\n";
			std::vector<User*> following = user->get_following();
			for (User* u : following) {
				std::cout << u->get_name() << "\n";
			}
		} else if (in == 3) {
			std::cout << "The following users are following you:\n";
			std::vector<User*> follower = user->get_followers();
			for (User* u : follower) {
				std::cout << u->get_name() << "\n";
			}
		} else if (in == 4) {
			std::string name;
			std::cout << "Please enter the username to block: ";
			std::cin.ignore();
			getline(std::cin, name);
			Option<User*> opt_user = media.get_user(name);
			if (opt_user.has_value()) {
				User* u = opt_user.get();
				user->block(u);
				user->unfollow(u);
				user->remove_follower(u);
				u->unfollow(user);
				std::cout << "Successfully blocked user.\n";
			} else {
				std::cout << "Unable to find user.\n";
			}
		} else if (in == 5) {
			std::string name;
			std::cout << "Please enter the username to follow: ";
			std::cin.ignore();
			getline(std::cin, name);
			Option<User*> opt_user = media.get_user(name);
			if (opt_user.has_value()) {
				User* other = opt_user.get();
				if (user->is_blocked(other) || other->is_blocked(user)) {
					std::cout << "Either you or the other user have blocked the other!\n";
				} else {
					other->add_follower(user);
					user->follow(other);
					std::cout << "Successfully followed user.\n";
				}
			} else {
				std::cout << "Unable to find user.\n";
			}
		} else if (in == 6) {
			std::string name;
			std::cout << "Please enter the username to unblock: ";
			std::cin.ignore();
			getline(std::cin, name);
			Option<User*> opt_user = media.get_user(name);
			if (opt_user.has_value()) {
				User* u = opt_user.get();
				user->unblock(u);
				std::cout << "Successfully unblocked user.\n";
			} else {
				std::cout << "Unable to find user.\n";
			}
		} else if (in == 7) {
			std::string name;
			std::cout << "Please enter the username to unfollow: ";
			getline(std::cin, name);
			Option<User*> opt_user = media.get_user(name);
			if (opt_user.has_value()) {
				User* other = opt_user.get();
				other->remove_follower(user);
				user->unfollow(other);
				std::cout << "Successfully unfollowed user.\n";
			} else {
				std::cout << "Unable to find user.\n";
			}
		} else if (in != 0) {
			std::cout << "Invalid input! Please try again.\n";
		}
	} while (in != 0);
}

void manage_posts(SocialMedia& media, User* user) {
	int in;
	do {
		std::cout << "Please select an action:\n";
		std::cout << "0 - Exit\n";
		std::cout << "1 - Create a Regular Post\n";
		std::cout << "2 - Delete a Post\n";
		std::cout << ">> ";
		std::cin >> in;
		if (in == 1) {
			media.add_post(create_regular_post(user, media.next_post_id()));
		} else if (in == 2) {
			std::cout << "Showing your created posts:\n";
			Paginator<Post*> paginator(user->get_posts(), print_post);
			bool is_done = false;
			do {
				std::cout << "\n";
				Option<Post*> p = paginator.display();
				if (p.has_value()) {
					Post* post = p.get();
					int in;
					do {
						std::cout << "You have selected the post: " << post->get_title() << "\n";
						std::cout << "Do you wish to delete it?\n";
						std::cout << "0 - No\n";
						std::cout << "1 - Yes\n";
						std::cout << ">> ";
						std::cin >> in;
						if (in == 1) {
							post->get_creator()->remove_post(post);
							media.delete_post(post->get_id());
							std::cout << "Successfully deleted post!\n";
						} else if (in != 0) {
							std::cout << "Invalid input! Please try again.\n";
						}
					} while (in != 0);
				} else {
					is_done = true;
				}
			} while (!is_done);

		} else if (in != 0) {
			std::cout << "Invalid input! Please try again.\n";
		}
	} while (in != 0);
}

void manage_feed(SocialMedia& media, User* user, const std::vector<Post*>& posts) {
	Paginator<Post*> paginator(posts, print_post);
	bool is_done = false;
	do {
		std::cout << "\n";
		Option<Post*> p = paginator.display();
		if (p.has_value()) {
			Post* post = p.get();
			std::cout << "\n";
			std::cout << "You have selected the post: " << post->get_title() << "\n";
			if (post->has_liked(user)) {
				int in;
				do {
					std::cout << "You have liked this post before.\n";
					std::cout << "0 - Exit\n";
					std::cout << "1 - Un-like post\n";
					std::cout << "2 - Repost\n";
					std::cout << "3 - Reply to Post";
					std::cout << ">> ";
					std::cin >> in;
					if (in == 1) {
						post->remove_like(user);
					} else if (in == 2) {
						media.add_post(create_repost(post, user, media.next_post_id()));
					} else if (in == 3) {
						media.add_post(create_reply_post(post, user, media.next_post_id()));
					} else if (in != 0) {
						std::cout << "Invalid input! Please try again.\n";
					}
				} while (in != 0);
			} else {
				int in;
				do {
					std::cout << "You have not liked this post before.\n";
					std::cout << "0 - Exit\n";
					std::cout << "1 - Like post\n";
					std::cout << "2 - Repost\n";
					std::cout << "3 - Reply to Post";
					std::cout << ">> ";
					std::cin >> in;
					if (in == 1) {
						post->add_like(user);
					} else if (in == 2) {
						media.add_post(create_repost(post, user, media.next_post_id()));
					} else if (in == 3) {
						media.add_post(create_reply_post(post, user, media.next_post_id()));
					} else if (in != 0) {
						std::cout << "Invalid input! Please try again.\n";
					}
				} while (in != 0);
			}
		} else {
			is_done = true;
		}
	} while (!is_done);
}

void main_page(SocialMedia& media, User* user) {
	int in;
	do {
		std::cout << "Welcome, " << user->get_name() << "!\n";
		std::cout << "Please choose an action:\n";
		std::cout << "0 - Exit\n";
		std::cout << "1 - Manage Users\n";
		std::cout << "2 - Manage Posts\n";
		std::cout << "3 - Show Interest Feed\n";
		std::cout << "4 - Show Following Feed\n";
		std::cout << "5 - Save\n";
		std::cout << ">> ";
		std::cin >> in;
		if (in == 1) {
			manage_users(media, user);
		} else if (in == 2) {
			manage_posts(media, user);
		} else if (in == 3) {
			std::vector<Post*> posts = media.show_interest_feed(user);
			std::cout << "Showing your interest feed:\n";
			manage_feed(media, user, posts);
		} else if (in == 4) {
			std::vector<Post*> posts = media.show_following_feed(user);
			std::cout << "Showing your following feed:\n";
			manage_feed(media, user, posts);
		} else if (in == 5) {
			std::cout << "Please enter the path to save this file to:\n";
			std::cout << ">> ";
			std::string path;
			std::cin >> path;
			std::ofstream out(path);
			json j = media.to_json();
			out << j;
		} else if (in != 0) {
			std::cout << "Invalid input! Please try again.\n";
		}
	} while (in != 0);
}

void login(const json& json) {
	SocialMedia media(json);
	int in;
	do {
		std::cout << "Please login or create a new account:\n";
		std::cout << "0 - Exit\n";
		std::cout << "1 - Login\n";
		std::cout << "2 - Create an Account\n";
		std::cout << ">> ";
		std::cin >> in;
		if (in == 1) {
			std::cout << "Please enter your username: ";
			std::string name;
			std::cin >> name;
			Option<User*> opt_user = media.get_user(name);
			if (opt_user.has_value()) {
				main_page(media, opt_user.get());
			} else {
				std::cout << "Invalid name!\n";
			}
		} else if (in == 2) {
			std::string name;
			bool is_valid = false;
			do {
				std::cout << "Please enter your username: ";
				std::cin >> name;
				if (media.has_user(name)) {
					std::cout << "This name is already taken! Try again.\n";
				} else {
					is_valid = true;
				}
			} while (!is_valid);

			int num_interests;
			std::vector<std::string> interests;

			std::cout << "Please enter the number of interests you have: ";
			std::cin >> num_interests;
			for (int i = 0; i < num_interests; i++) {
				std::string interest;
				std::cout << "Enter an interest (1 word only): ";
				std::cin >> interest;
				interests.push_back(interest);
			}
			User* cur = media.create_user(name, interests);
			main_page(media, cur);
		} else if (in != 0) {
			std::cout << "Invalid input! Please try again.\n";
		}
	} while (in != 0);
}
