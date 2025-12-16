#ifndef USER_H
#define USER_H

#include <vector>
#include <string>

#include "json.h"
using nlohmann::json;

#include "post.h"

class Post; // Forward declaration

/**
 * Class representing a user in our social media platform.
 *
 * A user has a name and a user ID, which is used to uniquely identify each user.
 *
 * Each user object internally maintains three vectors of user pointers:
 * - The `blocked` vector stores pointers to the users that have been blocked by this user;
 * - The `following` vector stores pointers to the users that this user is following; and 
 * - The `follower` vector stores pointers to the users that follow this user.
 *
 * Each user also stores a vector of post pointers for posts created by this user, 
 * and a vector of strings storing the interested topics of this user.
 */
class User {
	private:
		std::string name;
		int id;
		std::vector<User*> blocked;
		std::vector<User*> following;
		std::vector<User*> followers;
		std::vector<std::string> interests;
		std::vector<Post*> posts;
	public:
		/**
		 * Constructs a user with the specified name, user ID and interests.
		 *
		 * @param name A const reference to the name of the user
		 * @param id The user ID to use
		 * @param interests The interests of this user
		 */
		User(const std::string& name, int id, const std::vector<std::string>& interests);
		
		/**
		 * Converts the user to its JSON representation.
		 *
		 * The JSON object should have the following fields:
		 * - "name", which stores the name of this user;
		 * - "id", which stores the ID of this user;
		 * - "blocked", which stores a list of user IDs blocked by this user;
		 * - "following", which stores a list of user IDs followed by this user;
		 * - "followers", which stores a list of user IDs following this user;
		 * - "interests", which stores a list of interests for this user; and 
		 * - "posts", which stores a list of post IDs made by this user.
		 *
		 * @return A JSON object with the fields specified above.
		 */
		json to_json() const;

		/**
		 * Gets the ID of the user.
		 *
		 * @return The user ID
		 */
		int get_id() const;

		/**
		 * Gets the name of the user.
		 *
		 * @return The username of this user
		 */
		const std::string& get_name() const;

		/**
		 * Blocks the given user by adding them to the `blocked` vector.
		 *
		 * Does nothing if the user is already blocked.
		 *
		 * @param user The user to block
		 */
		void block(User* const user);
		/**
		 * Unblocks the given user by removing them from the `blocked` vector.
		 * Does nothing if the user is not blocked.
		 *
		 * @param user The user to unblock
		 */
		void unblock(User* const user);
		/**
		 * Checks if the given user has been blocked.
		 *
		 * @param user The user to check
		 * @return True if the user has been blocked by this user; false otherwise
		 */
		bool is_blocked(User* const user) const;
		/**
		 * Gets the block vector of this user.
		 *
		 * @return A vector of the blocked users of this user
		 */
		const std::vector<User*>& get_blocked() const;
	
		/**
		 * Adds a follower for this user (i.e. the given user follows this user).
		 * If the given user is already a follower, do nothing.
		 *
		 * @param user The user to add to the follower vector
		 */
		void add_follower(User* const user);
		/**
		 * Removes a follower for this user (i.e. the given user unfollows this user).
		 * If the given user is not currently a follower, do nothing.
		 *
		 * @param user The user to remove from the follower vector
		 */
		void remove_follower(User* const user);
		/**
		 * Checks if the given user is a follower of this user.
		 *
		 * @param user The user to check
		 * @return True if the user is a follower of this user; false otherwise
		 */
		bool is_follower(User* const user) const;
		/**
		 * Gets the follower vector of this user.
		 *
		 * @return A vector of the followers of this user
		 */
		const std::vector<User*>& get_followers() const;
		
		/**
		 * Follows the given user (i.e. this user follows the given user).
		 * If this user is already following the given user, do nothing.
		 *
		 * @param user The user to add to the follower vector
		 */
		void follow(User* const user);
		/**
		 * Unfollows the given user (i.e. this user unfollows the given user).
		 * If this user is not currently following the given user, do nothing.
		 *
		 * @param user The user to remove from the follower vector
		 */
		void unfollow(User* const user);
		/**
		 * Checks if a user is following the given user.
		 *
		 * @param user The user to check
		 * @param True if this user is following the given user; false otherwise
		 */
		bool is_following(User* const user) const;
		/**
		 * Gets the following vector of this user.
		 *
		 * @return A vector of the following users of this user
		 */
		const std::vector<User*>& get_following() const;

		/**
		 * Gets the interests of this user.
		 * This is used to determine what posts should show up on the user's interest feed.
		 *
		 * @return A vector of the interests of this user
		 */
		const std::vector<std::string>& get_interests() const;

		/**
		 * Adds a post to this user's post history.
		 *
		 * If the post already exists, do nothing.
		 *
		 * @param post The post to add
		 */
		void add_post(Post* const post);
		/**
		 * Removes a post from this user's post history.
		 *
		 * If the post is not in the user's history, do nothing.
		 *
		 * @param post The post to remove
		 */
		void remove_post(Post* const post);

		/**
		 * Gets the post history of this user.
		 *
		 * @return The post history vector of this user
		 */
		const std::vector<Post*>& get_posts() const;

		/**
		 * Computes the popularity score of a user from their post popularity score only.
		 *
		 * @return The sum of the base post popularity of this user
		 */
		double compute_popularity_from_posts() const;
		/**
		 * Computes the overall popularity score of a user from their followers and their posts.
		 *
		 * The overall popularity score of a user is the sum of their popularity from posts and 
		 * their popularity from followers.
		 *
		 * To compute the follower popularity, first compute the total number of followers which this user's followers have.
		 * Duplicates are counted as well, and no special handling is required (simply count the number of followers of followers).
		 *
		 * Then, for each follower of this user, divide their follower count with the sum calculated in the above step,
		 * then multiply the value with the post popularity of the follower.
		 *
		 * If the follower of follower count is zero, use 1 as the value instead of using the formula above.
		 *
		 * The popularity from followers is the sum of the values calculated in the previous step.
		 *
		 * @return The overall popularity score computed by the sum of the post popularity and the follower popularity
		 */
		double compute_total_popularity() const;
};

#endif
