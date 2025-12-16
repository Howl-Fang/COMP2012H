#ifndef SOCIAL_H
#define SOCIAL_H
#include <string>
#include <vector>

#include "json.h"
using nlohmann::json;

#include "option.h"
#include "user.h"
#include "post.h"

/**
 * Class for storing the data of the social media platform.
 *
 * Also contains the algorithms for suggesting friends and posts to a user.
 */
class SocialMedia {
	private:
		std::vector<User*> users;
		std::vector<Post*> posts;
	public:
		/**
		 * Constructs a SocialMedia instance with no users or posts.
		 */
		SocialMedia();
		/**
		 * Constructs a SocialMedia instance from the given JSON.
		 *
		 * First, read from the "users" list and create all users 
		 * without initializing their block, following or follower vectors.
		 *
		 * Then, read each user in the users lists again, and add the 
		 * block, following and follower users to each user 
		 * (since the user objects themselves have now been initialized).
		 *
		 * Finally, add the post objects by reading the "posts" lists.
		 * The method should be able to create a correct posts vector even if the posts 
		 * list is not in order of post ID.
		 *
		 * @param j The JSON used to initialize the social media
		 */
		SocialMedia(const json& j);
		/**
		 * Destructs the social media. Frees all dynamic objects stored.
		 */
		~SocialMedia();
		/**
		 * Converts the class to JSON for file storage.
		 * 
		 * The JSON object should have two lists:
		 * - The "posts" list, which contains the posts of this social media.
		 *   You should convert each post to JSON as well.
		 * - The "users" list, which contains the users of this social media.
		 *
		 * @return A JSON object representing the state of the social media
		 */
		json to_json() const;
	
		/**
		 * Checks if a user with the given name exists in this social media.
		 * Names must be unique.
		 *
		 * @param name The name of the user to check
		 * @return True if the name exists in the social media, false otherwise
		 */
		bool has_user(const std::string& name) const;
		/**
		 * Checks if a user with the given ID exists in the social media.
		 * IDs must be unique.
		 *
		 * @param id The user ID to check
		 * @return True if the ID exists in the social media, false otherwise
		 */
		bool has_user(int user_id) const;
		/**
		 * Creates a user with the given name and interests.
		 * 
		 * The user ID is either:
		 * - 0, if no users exist; or
		 * - the ID of the last user in the `users` vector, plus one
		 *
		 * Throws `std::invalid_argument` if the username already exists.
		 *
		 * @param user_name The username of the user to create; must not already exist
		 * @param interest The interests of the user; used for recommending posts
		 *
		 * @return A pointer to the created user object
		 */
		User* create_user(const std::string& user_name, const std::vector<std::string>& interests);
		
		/**
		 * Optionally gets a user by their name.
		 *
		 * @param name The name to try to retrieve a user by
		 * @return An Option containing the user with the given name if it exists,
		 *         or an empty Option otherwise
		 */
		Option<User*> get_user(const std::string& name) const;
		/**
		 * Optionally gets a user by their ID.
		 *
		 * @param user_id The user ID to try to retrieve a user by
		 * @return An Option containing the user with the given ID if it exists,
		 *         or an empty Option otherwise
		 */
		Option<User*> get_user(int user_id) const;

		/**
		 * Generates the next post ID.
		 *
		 * Returns either:
		 * - 0, if no posts exist; or
		 * - the ID of the last post in the `posts` vector, plus one
		 *
		 * @return The next post ID, as specified above
		 */
		int next_post_id() const;
		/**
		 * Adds a post to the social media platform.
		 *
		 * After this operation, the social media should own the post and 
		 * hence be responsible for deleting it.
		 *
		 * You may assume that the user(s) have already been updated to have a pointer to this post.
		 *
		 * If the post already exists, do nothing.
		 *
		 * @param post The post to add
		 */
		void add_post(Post* const post);
		/**
		 * Deletes a post by its ID if it exists.
		 * If a post quoted in a repost or a reply post is deleted, 
		 * you should also delete the corresponding repost or reply post.
		 *
		 * @param post_id The ID of the post to delete
		 */
		void delete_post(int post_id);
		/**
		 * Optionally gets a post with the given ID if it exists.
		 *
		 * @param post_id The ID to find the corresponding post for
		 * @return An Option containing the post if it exists; or an empty Option otherwise.
		 */
		Option<Post*> get_post(int post_id) const;

		/**
		 * Recommend 10 accounts to follow for the given user, sorted by relevance.
		 * 
		 * Do not include any recommendation(s) which:
		 * - Is the given user; or
		 * - Are already followed by the given user; or
		 * - Have been blocked by the given user; or
		 * - Have blocked the given user; or
		 * - Have a relevancy score of zero.
		 *
		 * First, recommend accounts which the user is more likely to follow based on existing data. 
		 * To implement this, consider the `following` vector as a graph and run breadth-first 
		 * search on the graph. 
		 *
		 * The relevance is computed as $3 * (0.8) ^ (k - 1) * m$, where $k$
		 * is the number of users which you need to traverse in order to reach the given user,
		 * and $m$ is 2 if the account already follows you and 1 otherwise.
		 *
		 * Given that the current user is A, there exists users B and C, 
		 * and `A -> B` means A is following B:
		 * - If `A -> B -> C`, then the $k$ value for C with respect to A is 3.
		 * - If `A -> B`, then the $k$ value for B with respect to A is 2.
		 *
		 * Then, recommend users from the user list based on their number of matching interests
		 * if there are insufficient users from the first round. Use the cosine distance of the 
		 * interest vectors of users as the relevancy.
		 *
		 * If there are still insufficient users, return the most amount of users that 
		 * you can gather. If there are ties in relevance, break them by using alphabetical 
		 * order of the username ascending.
		 *
		 * @param user The user to recommend accounts for
		 * @return A vector of (maximally) length 10 of user pointers which are recommended 
		 *         for the given user
		 */
		std::vector<User*> recommend_accounts(User* const user) const;

		/**
		 * Suggests posts for the given user, based on their interests.
		 *
		 * First, filter all posts by checking whether they contain at least one tag 
		 * which is in the `interests` vector of the given user.
		 * Do not suggest posts which are either made by, or is a reply to, or reposts a blocked 
		 * user of the given user.
		 *
		 * Then, sort the posts by their computed overall popularity score.
		 * Break ties by using the post ID in ascending order.
		 *
		 * @param user The user to recommend posts for, based on their interests
		 * @return A vector containing the recommended posts
		 */
		std::vector<Post*> show_interest_feed(User* const user) const;
		/**
		 * Suggests posts for the given user, based on what accounts they follow.
		 *
		 * To discover posts, run breadth-first search for users in the `following` vector 
		 * with a depth of up to 3, then retrieve all posts by these users.
		 * Do not suggest posts which are either made by, or is a reply to, or reposts a blocked 
		 * user of the given user.
		 *
		 * Then, sort the posts by the computed overall popularity score.
		 * Break ties by using the post ID in ascending order.
		 */
		std::vector<Post*> show_following_feed(User* const user) const;
};
#endif
