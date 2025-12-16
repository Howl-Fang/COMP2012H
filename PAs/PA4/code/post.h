#ifndef POST_H
#define POST_H

#include <string>
#include <cstdint>

#include "user.h"
#include "utils.h"
#include "option.h"

class User; // Forward declaration

/**
 * An abstract base class for all posts made on this social media.
 */
class Post {
	private:
		std::string title;
		User* creator;
		std::vector<User*> liked;
		std::vector<std::string> tags;
		int id;
	public:
		/**
		 * Constructs a Post with the given title, creator and tags.
		 *
		 * @param title The title of the post
		 * @param creator The creator of the post
		 * @param tags The tags of the post
		 * @param id The ID of the post
		 */
		Post(const std::string& title, User* const creator, 
			 const std::vector<std::string>& tags, int id);
		/**
		 * Destructs this post. Provided for use in inheritance.
		 */
		virtual ~Post();
		/**
		 * Gets the title of this post.
		 *
		 * @return The title of the post
		 */
		const std::string& get_title() const;
		/**
		 * Gets the creator of this post.
		 *
		 * @return A pointer to the creator of this post
		 */
		User* get_creator() const;
		/**
		 * Gets the tags associated with this post.
		 *
		 * @return A const reference to the tags of this post
		 */
		const std::vector<std::string>& get_tags() const;
		/**
		 * Gets the ID of this post.
		 *
		 * @return The ID of the post
		 */
		int get_id() const;

		/**
		 * Adds a like from the given user.
		 * If the user has already liked the post, do nothing.
		 *
		 * @param user The user to add a like from
		 */
		void add_like(User* const user);
		/**
		 * Removes a like from the given user.
		 * If the user has not previously liked the post, do nothing.
		 *
		 * @param user The user to remove a like from
		 */
		void remove_like(User* const user);
		/**
		 * Checks if a given user has liked this post before.
		 *
		 * @param user The user to check
		 * @return True if the user has liked this post before; false otherwise
		 */
		bool has_liked(User* const user) const;
		/**
		 * Gets the number of likes on this post.
		 *
		 * @return The number of likes on this post
		 */
		int get_likes() const;

		/**
		 * Prints line(s) representing the post.
		 * This function is pure virtual, and should be overridden by subclasses.
		 */
		virtual void display() const = 0;
		/**
		 * Computes the base popularity of the post, based only on likes and boost factors.
		 * Does not take into account the posting user's popularity score.
		 *
		 * This function is pure virtual, and should be overridden by subclasses.
		 */
		virtual double compute_base_popularity() const = 0;
		/**
		 * Computes the overall popularity of this post.
		 * The overall popularity is based on the weightened sum of the 
		 * base popularity and the posting user's overall popularity.
		 *
		 * The formula is $0.7 * base_popularity + 0.3 * user_popularity$.
		 *
		 * @return The overall popularity of the post, based on the formula given.
		 */
		double compute_overall_popularity() const;

		/**
		 * Converts a post to JSON. Subclasses should override this to add additional fields.
		 * This method adds the following fields:
		 * - The "title" field, which stores the title of the post; 
		 * - The "creator" field, which stores the user ID of the creator of the post;
		 * - The "liked" field, which stores the user IDs of users who have liked the post as a list;
		 * - The "tags" field, which stores the tags of the post as a list; and 
		 * - The "id" field, which stores the ID of the post.
		 *
		 * @return A JSON object with the fields above which represent the Post object
		 */
		virtual json to_json() const;

		/**
		 * Optionally gets the original post of this post, if it exists.
		 * By default, return an empty Option.
		 *
		 * Should be overridden by subclasses which have an original post.
		 *
		 * @return An empty Option since not all posts have a original post
		 */
		virtual Option<Post*> get_original() const;
};

/**
 * Class representing a regular post, with some text and (optionally) a vector of bytes representing some media.
 *
 * As storing bytes directly is difficult, we will use bsse 64 to encode the image and to store it as text while converting the post to JSON.
 */
class RegularPost : public Post {
	private:
		std::string content;
		std::vector<uint8_t> media;
	public:
		/**
		 * Constructs a regular post with the given content.
		 * 
		 * @param title The title of the post
		 * @param creator The creator of the post
		 * @param tags The tags of the post
		 * @param id The ID of the post
		 * @param content The content of the post
		 */
		RegularPost(const std::string& title, User* const creator, 
			 const std::vector<std::string>& tags, int id,
			 const std::string& content);
		/**
		 * Constructs a regular post with the given content and media.
		 *
		 * @param title The title of the post
		 * @param creator The creator of the post
		 * @param tags The tags of the post
		 * @param id The ID of the post
		 * @param content The content of the post
		 * @param media A byte array representing the media embedded to this post
		 */
		RegularPost(const std::string& title, User* const creator, 
			 const std::vector<std::string>& tags, int id,
			 const std::string& content, const std::vector<uint8_t>& media);

		/**
		 * Prints the title, text and (optionally) media.
		 *
		 * Print the following on separate lines, in sequence:
		 * - "Title:\t", followed by the post title.
		 * - "Text:\t", followed by the content.
		 * - "Media:\t", followed by either "None" if the post does not have any media,
		 *   or the first 30 characters of the base64-encoded media if it exists.
		 * - "Liked by:\t", followed by the number of people who liked the post and " people".
		 */
		void display() const override;
		/**
		 * The base popularity of a regular post is based on the number of likes.
		 * If the media vector is not empty, apply a 20% bonus.
		 *
		 * @return The base popularity of a regular post
		 */
		double compute_base_popularity() const override;

		/**
		 * Converts this regular post to a JSON object.
		 * 
		 * In addition to the items in the regular post, this method should also add three fields:
		 * - The "content" field, which contains the content of the post;
		 * - The "media" field, which contains the base64-encoded string of the media if it exists,
		 *   or an empty string otherwise; and
		 * - The "type" field, which stores the string "regular".
		 *
		 * @return A JSON object representing this regular post
		 */
		json to_json() const override;
};

/**
 * Class representing a repost. A repost only links to another post, with no additional properties.
 * However, do note that likes are counted separately for posts and reposts (and they do not influence each other).
 */
class Repost : public Post {
	private:
		Post* original;
	public:
		/**
		 * Constructs a repost with the specified original post.
		 * 
		 * @param title The title of the post
		 * @param creator The creator of the post
		 * @param tags The tags of the post
		 * @param id The ID of the post
		 * @param original The original post to repost
		 */
		Repost(const std::string& title, User* const creator, 
			 const std::vector<std::string>& tags, int id,
			 Post* original);
		
		/**
		 * Prints the title and original post title.
		 *
		 * Print the following on separate lines, in sequence:
		 * - "Title:\t", followed by the post title.
		 * - "Reposts:\t", followed by the original post title.
		 * - "Liked by:\t", followed by the number of people who liked the post and " people".
		 */
		void display() const override;
		/**
		 * The base popularity of a repost is the number of likes 
		 * plus 20% of the original post's base popularity.
		 */
		double compute_base_popularity() const override;

		/**
		 * Converts the repost to a JSON object.
		 *
		 * In addition to the items in the regular post, this method should also add two fields:
		 * - The "original" field, which stores the ID of the original post of this repost; and
		 * - The "type" field, which stores the string "repost".
		 *
		 * @return A JSON object representing this repost
		 */
		json to_json() const override;

		/**
		 * Gets the original post of this repost.
		 *
		 * @return An Option containing the original post of this repost
		 */
		Option<Post*> get_original() const override;
};

/**
 * Class representing a reply to another post. A reply post contains some additional text which acts as a reply for the other post.
 */
class ReplyPost : public Post {
	private:
		Post* original;
		std::string reply_text;
	public:
		/**
		 * Constructs a reply post with the specified original post and reply text.
		 * 
		 * @param title The title of the post
		 * @param creator The creator of the post
		 * @param tags The tags of the post
		 * @param id The ID of the post
		 * @param original The original post to repost
		 * @param reply_text The reply text of this reply post
		 */
		ReplyPost(const std::string& title, User* const creator, 
			 const std::vector<std::string>& tags, int id,
			 Post* original, const std::string& reply_text);

		/**
		 * Prints the title, the original post title and the reply text.
		 *
		 * Print the following on separate lines, in sequence:
		 * - "Title:\t", followed by the post title.
		 * - "Reposts:\t", followed by the original post title.
		 * - "Reply":\t", followed by the reply text.
		 * - "Liked by:\t", followed by the number of people who liked the post and " people".
		 */
		void display() const override;
		/**
		 * The base popularity of a reply post is the number of likes 
		 * plus 20% of the original's base popularity. After this, apply a 10% bonus to the sum.
		 */
		double compute_base_popularity() const override;

		/**
		 * Converts this reply post into a JSON object.
		 *
		 * In addition to the items in the regular post, this method should also add three fields:
		 * - The "original" field, which stores the ID of the original post of this reply post;
		 * - The "reply_text" field, which stores the reply text to the original post; and
		 * - The "type" field, which stores the string "reply".
		 *
		 * @return A JSON object representing this reply post
		 */
		json to_json() const override;

		/**
		 * Gets the original post of this reply post.
		 *
		 * @return An Option containing the original post of this reply post
		 */
		Option<Post*> get_original() const override;
};

#endif
