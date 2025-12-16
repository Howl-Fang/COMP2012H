#include <iostream>

#include "json.h"
using nlohmann::json;

#include "option.h"
#include "post.h"
#include "ui.h"

class DummyPost : public Post {
	private:
		double base_popularity;
	public:
		DummyPost(const std::string& title, User* const creator, 
				  const std::vector<std::string>& tags, int id, double base_popularity) :
			Post(title, creator, tags, id), base_popularity(base_popularity) {};
		void display() const override {}
		double compute_base_popularity() const override { return base_popularity; }
};

void run_util_tests(int i) {
	if (i == 1) {
		std::cout << "Testing to_base64\n";
		std::vector<uint8_t> vec = {0x48, 0xd0, 0x0f};
		std::cout << "The base64 encoded string is " << to_base64(vec) << ".\n";
	} else if (i == 2) {
		std::cout << "Testing to_base64\n";
		std::vector<uint8_t> vec = {0xca, 0xfe, 0xba, 0xbe};
		std::cout << "The base64 encoded string is " << to_base64(vec) << ".\n";
	} else if (i == 3) {
		std::cout << "Testing from_base64\n";
		std::vector<uint8_t> vec = from_base64("SNAP");
		std::cout << "The decoded bytes are ";
		for (size_t i = 0; i < vec.size(); i++) {
			std::cout << std::setfill('0') << std::setw(2)
				<< std::hex << static_cast<int>(vec[i]) << " ";
		}
		std::cout << "\n";
	} else if (i == 4) {
		std::cout << "Testing from_base64\n";
		std::vector<uint8_t> vec = from_base64("yv66vg==");
		std::cout << "The decoded bytes are ";
		for (size_t i = 0; i < vec.size(); i++) {
			std::cout << std::setfill('0') << std::setw(2)
				<< std::hex << static_cast<int>(vec[i]) << " ";
		}
		std::cout << "\n";
	} else if (i == 5) {
		std::cout << "Testing cosine_sim\n";
		std::vector<std::string> one{"metroidvania", "games"};
		std::vector<std::string> two{"metroidvania", "knowledge", "design"};
		std::cout << "The cosine similarity of the two vectors is " << cosine_sim(one, two) << ".\n";
	} else {
		std::cerr << "Impossible: Invalid test number for utils tests?\n";
	}
}

void run_post_tests(int i) {
	if (i == 6) {
		std::cout << "Testing Post::get_likes / Post::has_liked / Post::add_like / Post::remove_like\n";
		std::vector<std::string> one_interests{"Sleeping", "Flying"};
		std::vector<std::string> two_interests{"Explosions", "Science"};
		std::vector<std::string> p_tags{"Spaceship", "Giant's Deep"};
		User user_one("Gabbro", 0, one_interests);
		User user_two("Pye", 1, two_interests);
		DummyPost post("Has anyone seen my ship?", &user_one, p_tags, 0, 0.1);
		
		post.add_like(&user_one);
		post.add_like(&user_two);
		std::cout << "The first user " << (post.has_liked(&user_one) ? "has" : "has not") << " liked this post!\n";
		std::cout << "The total number of likes is " << post.get_likes() << ".\n";
		post.remove_like(&user_one);
		std::cout << "The first user " << (post.has_liked(&user_one) ? "has" : "has not") << " liked this post!\n";
		std::cout << "The total number of likes is " << post.get_likes() << ".\n";
	} else if (i == 7) {
		std::cout << "Testing Post::get_likes / Post::has_liked / Post::add_like / Post::remove_like\n";
		std::cout << "Testing Post::get_likes / Post::has_liked / Post::add_like / Post::remove_like\n";
		std::vector<std::string> one_interests{"Sleeping", "Flying"};
		std::vector<std::string> two_interests{"Explosions", "Science"};
		std::vector<std::string> p_tags{"Spaceship", "Giant's Deep"};
		User user_one("Gabbro", 0, one_interests);
		User user_two("Pye", 1, two_interests);
		DummyPost post("Has anyone seen my ship?", &user_one, p_tags, 0, 0.1);
		
		post.remove_like(&user_two);
		post.add_like(&user_two);
		std::cout << "The first user " << (post.has_liked(&user_one) ? "has" : "has not") << " liked this post!\n";
		std::cout << "The total number of likes is " << post.get_likes() << ".\n";
		post.remove_like(&user_one);
		std::cout << "The first user " << (post.has_liked(&user_one) ? "has" : "has not") << " liked this post!\n";
		std::cout << "The total number of likes is " << post.get_likes() << ".\n";
	} else if (i == 8) {
		// Note: Tests 8, 9, and 10 require the `User` functions to be completed first
		// (since the overall popularity depends on the user popularity as well).
		std::cout << "Testing Post::compute_overall_popularity\n";
		std::vector<std::string> one_interests{"Black Hole Physics", "Metalcrafting"};
		std::vector<std::string> p_tags{"Support", "Mining"};
		User user_one("Poke", 0, one_interests);
		DummyPost post("Support for Warp Tower Construction", &user_one, p_tags, 0, 0.1);
		std::cout << "The overall popularity of the post is " << post.compute_overall_popularity() << ".\n";
	} else if (i == 9) {
		std::cout << "Testing Post::compute_overall_popularity\n";
		std::vector<std::string> one_interests{"Black Hole Physics", "Metalcrafting"};
		std::vector<std::string> two_interests{"Orbital Physics", "High-Energy Structural Physics"};
		std::vector<std::string> p_tags{"Support", "Mining"};
		User user_one("Poke", 0, one_interests);
		User user_two("Mallow", 1, two_interests);
		user_two.follow(&user_one);
		user_one.add_follower(&user_two);
		DummyPost post("Support for Warp Tower Construction", &user_one, p_tags, 0, 0.1);
		user_one.add_post(&post);
		std::cout << "The overall popularity of the post is " << post.compute_overall_popularity() << ".\n";
	} else if (i == 10) {
		// Note: this test requires `Repost` constructor.
		std::cout << "Testing Post::compute_overall_popularity\n";
		std::vector<std::string> one_interests{"Black Hole Physics", "Metalcrafting"};
		std::vector<std::string> two_interests{"Orbital Physics", "High-Energy Structural Physics"};
		std::vector<std::string> p_tags{"Support", "Mining"};
		std::vector<std::string> repost_tags{"Physics", "Help Needed"};
		User user_one("Poke", 0, one_interests);
		User user_two("Mallow", 1, two_interests);
		user_two.follow(&user_one);
		user_one.add_follower(&user_two);
		DummyPost post("Support for Warp Tower Construction", &user_one, p_tags, 0, 0.1);
		Repost repost("Other Applications of Physics", &user_two, repost_tags, 1, &post);
		user_one.add_post(&post);
		user_two.add_post(&repost);
		std::cout << "The overall popularity of the repost is " << repost.compute_overall_popularity() << ".\n";
	} else if (i == 11) {
		std::cout << "Testing RegularPost(..., const std::string&) constructor\n";
		std::vector<std::string> one_interests{"Stunt Flying", "Not Crashing"};
		std::vector<std::string> p_tags{"Anglerfish", "Wilderness Survival"};
		User user_one("Feldspar", 0, one_interests);
		RegularPost post("Surviving without Emergency Marshmallows", &user_one, p_tags, 0,
				"It turns out that you can make marshmallows using anglerfish bones for gelatin! Here's how...");
	} else if (i == 12) {
		std::cout << "Testing RegularPost(..., const std::string&, const std::vector<uint8_t>&) constructor\n";
		std::vector<uint8_t> media = {0x6d, 0x61, 0x72, 0x73, 0x68, 0x6d, 0x61, 0x6c, 0x6c, 0x6f, 0x77};
		std::vector<std::string> one_interests{"Stunt Flying", "Not Crashing"};
		std::vector<std::string> p_tags{"Anglerfish", "Wilderness Survival"};
		User user_one("Feldspar", 0, one_interests);
		RegularPost post("Surviving without Emergency Marshmallows", &user_one, p_tags, 0,
				"It turns out that you can make marshmallows using anglerfish bones for gelatin! Here's how...", media);
	} else if (i == 13) {
		std::cout << "Testing RegularPost::display\n";
		std::vector<std::string> one_interests{"Archaeology", "Discovery"};
		User user_one("Rieback", 0, one_interests);
		std::vector<std::string> p_tags{"Ancient Technology", "Rescue Mission"};
		RegularPost post("Help Needed! Stuck in ancient ruins", &user_one, p_tags, 0, "Please send help to Brittle Hollow! I've been stuck in the ruins for...");
		std::cout << "The displayed post looks like this:\n";
		post.display();
	} else if (i == 14) {
		std::cout << "Testing RegularPost::compute_base_popularity\n";
		std::vector<std::string> one_interests{"Archaeology", "Discovery"};
		std::vector<std::string> two_interests{"Stunt Flying", "Not Crashing"};
		User user_one("Rieback", 0, one_interests);
		User user_two("Feldspar", 1, one_interests);
		std::vector<std::string> p_tags{"Ancient Technology", "Rescue Mission"};
		RegularPost post("Help Needed! Stuck in ancient ruins", &user_one, p_tags, 0, "Please send help to Brittle Hollow! I've been stuck in the ruins for...");
		post.add_like(&user_one);
		post.add_like(&user_two);
		std::cout << "The base popularity score of the post is: " << post.compute_base_popularity() << ".\n";
	} else if (i == 15) {
		std::cout << "Testing RegularPost::compute_base_popularity\n";
		std::vector<uint8_t> media = {0x6d, 0x61, 0x72, 0x73, 0x68, 0x6d, 0x61, 0x6c, 0x6c, 0x6f, 0x77};
		std::vector<std::string> one_interests{"Stunt Flying", "Not Crashing"};
		std::vector<std::string> p_tags{"Anglerfish", "Wilderness Survival"};
		User user_one("Feldspar", 0, one_interests);
		RegularPost post("Surviving without Emergency Marshmallows", &user_one, p_tags, 0,
				"It turns out that you can make marshmallows using anglerfish bones for gelatin! Here's how...", media);
		post.add_like(&user_one);
		std::cout << "The base popularity of the post is: " << post.compute_base_popularity() << ".\n";
	} else if (i == 16) {
		std::cout << "Testing RegularPost::to_json\n";
		std::vector<std::string> one_interests{"Archaeology", "Discovery"};
		std::vector<std::string> two_interests{"Stunt Flying", "Not Crashing"};
		User user_one("Rieback", 0, one_interests);
		User user_two("Feldspar", 1, one_interests);
		std::vector<std::string> p_tags{"Ancient Technology", "Rescue Mission"};
		RegularPost post("Help Needed! Stuck in ancient ruins", &user_one, p_tags, 0, "Please send help to Brittle Hollow! I've been stuck in the ruins for...");
		post.add_like(&user_one);
		post.add_like(&user_two);
		std::cout << "The JSON for this post object is:\n";
		std::cout << post.to_json() << "\n";
	} else if (i == 17) {
		std::cout << "Testing RegularPost::to_json\n";
		std::vector<uint8_t> media = {0x6d, 0x61, 0x72, 0x73, 0x68, 0x6d, 0x61, 0x6c, 0x6c, 0x6f, 0x77};
		std::vector<std::string> one_interests{"Stunt Flying", "Not Crashing"};
		std::vector<std::string> p_tags{"Anglerfish", "Wilderness Survival"};
		User user_one("Feldspar", 0, one_interests);
		RegularPost post("Surviving without Emergency Marshmallows", &user_one, p_tags, 0,
				"It turns out that you can make marshmallows using anglerfish bones for gelatin! Here's how...", media);
		post.add_like(&user_one);
		std::cout << "The JSON for this post object is:\n";
		std::cout << post.to_json() << "\n";
	} else if (i == 18) {
		std::cout << "Testing RegularPost::get_original\n";	
		std::vector<uint8_t> media = {0x6d, 0x61, 0x72, 0x73, 0x68, 0x6d, 0x61, 0x6c, 0x6c, 0x6f, 0x77};
		std::vector<std::string> one_interests{"Stunt Flying", "Not Crashing"};
		std::vector<std::string> p_tags{"Anglerfish", "Wilderness Survival"};
		User user_one("Feldspar", 0, one_interests);
		RegularPost post("Surviving without Emergency Marshmallows", &user_one, p_tags, 0,
				"It turns out that you can make marshmallows using anglerfish bones for gelatin! Here's how...", media);
		post.add_like(&user_one);
		std::cout << "The original post of this post is: " << post.get_original() << ".\n";
	} else if (i == 19) {
		std::cout << "Testing Repost::Repost\n";
		std::vector<std::string> one_interests{"Astronomy", "Exploration"};
		std::vector<std::string> two_interests{"Astronomy", "Science"};
		std::vector<std::string> one_tags{"Star Chart", "Stargazing"};
		std::vector<std::string> two_tags{"More Observations", "Star Chart"};
		User user_one("Chert", 0, one_interests);
		User user_two("Hornfels", 1, two_interests);
		RegularPost post("Star Chart Updates, Day 314", &user_one, one_tags, 0, "It's Day 314 of Star Chart updates, brought to you by Chert! Today is...");
		Repost repost("Interesting Observations for Day 314", &user_two, two_tags, 1, &post);
	} else if (i == 20) {
		std::cout << "Testing Repost::display\n";
		std::vector<std::string> one_interests{"Astronomy", "Exploration"};
		std::vector<std::string> two_interests{"Astronomy", "Science"};
		std::vector<std::string> one_tags{"Star Chart", "Stargazing"};
		std::vector<std::string> two_tags{"More Observations", "Star Chart"};
		User user_one("Chert", 0, one_interests);
		User user_two("Hornfels", 1, two_interests);
		RegularPost post("Star Chart Updates, Day 314", &user_one, one_tags, 0, "It's Day 314 of Star Chart updates, brought to you by Chert! Today is...");
		Repost repost("Interesting Observations for Day 314", &user_two, two_tags, 1, &post);
		std::cout << "The displayed post looks like this:\n";
		repost.display();
	} else if (i == 21) {
		std::cout << "Testing Repost::compute_base_popularity\n";
		std::vector<std::string> one_interests{"Astronomy", "Exploration"};
		std::vector<std::string> two_interests{"Astronomy", "Science"};
		std::vector<std::string> one_tags{"Star Chart", "Stargazing"};
		std::vector<std::string> two_tags{"More Observations", "Star Chart"};
		User user_one("Chert", 0, one_interests);
		User user_two("Hornfels", 1, two_interests);
		RegularPost post("Star Chart Updates, Day 314", &user_one, one_tags, 0, "It's Day 314 of Star Chart updates, brought to you by Chert! Today is...");
		Repost repost("Interesting Observations for Day 314", &user_two, two_tags, 1, &post);
		std::cout << "The base popularity of the repost is: " << repost.compute_base_popularity() << ".\n";
	} else if (i == 22) {
		std::cout << "Testing Repost::compute_base_popularity\n";
		std::vector<std::string> one_interests{"Astronomy", "Exploration"};
		std::vector<std::string> two_interests{"Astronomy", "Science"};
		std::vector<std::string> three_interests{"Astronomy", "Mechanics"};
		std::vector<std::string> one_tags{"Star Chart", "Stargazing"};
		std::vector<std::string> two_tags{"More Observations", "Star Chart"};
		User user_one("Chert", 0, one_interests);
		User user_two("Hornfels", 1, two_interests);
		User user_three("Esker", 2, three_interests);
		RegularPost post("Star Chart Updates, Day 314", &user_one, one_tags, 0, "It's Day 314 of Star Chart updates, brought to you by Chert! Today is...");
		Repost repost("Interesting Observations for Day 314", &user_two, two_tags, 1, &post);

		user_one.add_post(&post);
		user_two.add_post(&repost);
		post.add_like(&user_one);
		post.add_like(&user_two);
		post.add_like(&user_three);
		repost.add_like(&user_two);
		repost.add_like(&user_three);
		std::cout << "The base popularity of the repost is: " << repost.compute_base_popularity() << ".\n";
	} else if (i == 23) {
		std::cout << "Testing Repost::to_json\n";
		std::vector<std::string> one_interests{"Astronomy", "Exploration"};
		std::vector<std::string> two_interests{"Astronomy", "Science"};
		std::vector<std::string> three_interests{"Astronomy", "Mechanics"};
		std::vector<std::string> one_tags{"Star Chart", "Stargazing"};
		std::vector<std::string> two_tags{"More Observations", "Star Chart"};
		User user_one("Chert", 0, one_interests);
		User user_two("Hornfels", 1, two_interests);
		User user_three("Esker", 2, three_interests);
		RegularPost post("Star Chart Updates, Day 314", &user_one, one_tags, 0, "It's Day 314 of Star Chart updates, brought to you by Chert! Today is...");
		Repost repost("Interesting Observations for Day 314", &user_two, two_tags, 1, &post);
		user_one.add_post(&post);
		user_two.add_post(&repost);
		post.add_like(&user_one);
		post.add_like(&user_two);
		post.add_like(&user_three);
		repost.add_like(&user_two);
		repost.add_like(&user_three);

		std::cout << "The JSON representation of the repost is:\n";
		std::cout << repost.to_json() << "\n";
	} else if (i == 24) {
		std::cout << "Testing Repost::get_original\n";
		std::vector<std::string> one_interests{"Astronomy", "Exploration"};
		std::vector<std::string> two_interests{"Astronomy", "Science"};
		std::vector<std::string> three_interests{"Astronomy", "Mechanics"};
		std::vector<std::string> one_tags{"Star Chart", "Stargazing"};
		std::vector<std::string> two_tags{"More Observations", "Star Chart"};
		User user_one("Chert", 0, one_interests);
		User user_two("Hornfels", 1, two_interests);
		User user_three("Esker", 2, three_interests);
		RegularPost post("Star Chart Updates, Day 314", &user_one, one_tags, 0, "It's Day 314 of Star Chart updates, brought to you by Chert! Today is...");
		Repost repost("Interesting Observations for Day 314", &user_two, two_tags, 1, &post);

		std::cout << "The original post of the repost is: " << repost.get_original() << ".\n";
	} else if (i == 25) {
		std::cout << "Testing ReplyPost::ReplyPost\n";
		std::vector<std::string> one_interests{"Metallurgy", "Civil Engineering"};
		std::vector<std::string> two_interests{"Metallurgy", "Mining"};
		std::vector<std::string> one_tags{"Heat-Proof Construction", "Extreme Conditions"};
		std::vector<std::string> two_tags{"Backend Support"};
		User user_one("Coleus", 0, one_interests);
		User user_two("Oeno", 1, two_interests);
		RegularPost post("Constructing Heat-Proof Protection", &user_one, one_tags, 0, "Heat-proof construction has long been a troubling problem. One of the chief issues is...");
		ReplyPost reply("Backend Materials Support", &user_two, two_tags, 1, &post, "As one of the experts on high-temperature metallurgy, I have long been fascinated by the prospect...");
	} else if (i == 26) {
		std::cout << "Testing ReplyPost::display\n";
		std::vector<std::string> one_interests{"Metallurgy", "Civil Engineering"};
		std::vector<std::string> two_interests{"Metallurgy", "Mining"};
		std::vector<std::string> one_tags{"Heat-Proof Construction", "Extreme Conditions"};
		std::vector<std::string> two_tags{"Backend Support"};
		User user_one("Coleus", 0, one_interests);
		User user_two("Oeno", 1, two_interests);
		RegularPost post("Constructing Heat-Proof Protection", &user_one, one_tags, 0, "Heat-proof construction has long been a troubling problem. One of the chief issues is...");
		ReplyPost reply("Backend Materials Support", &user_two, two_tags, 1, &post, "As one of the experts on high-temperature metallurgy, I have long been fascinated by the prospect...");
		std::cout << "The displayed post looks like this:\n";
		reply.display();
	} else if (i == 27) {
		std::cout << "Testing ReplyPost::compute_base_popularity\n";
		std::vector<std::string> one_interests{"Metallurgy", "Civil Engineering"};
		std::vector<std::string> two_interests{"Metallurgy", "Mining"};
		std::vector<std::string> one_tags{"Heat-Proof Construction", "Extreme Conditions"};
		std::vector<std::string> two_tags{"Backend Support"};
		User user_one("Coleus", 0, one_interests);
		User user_two("Oeno", 1, two_interests);
		RegularPost post("Constructing Heat-Proof Protection", &user_one, one_tags, 0, "Heat-proof construction has long been a troubling problem. One of the chief issues is...");
		ReplyPost reply("Backend Materials Support", &user_two, two_tags, 1, &post, "As one of the experts on high-temperature metallurgy, I have long been fascinated by the prospect...");

		std::cout << "The base popularity of this reply post is " << reply.compute_base_popularity() << ".\n";
	} else if (i == 28) {
		std::cout << "Testing ReplyPost::compute_base_popularity\n";
		std::vector<std::string> one_interests{"Metallurgy", "Civil Engineering"};
		std::vector<std::string> two_interests{"Metallurgy", "Mining"};
		std::vector<std::string> three_interests{"Physics", "High-Energy Studies"};
		std::vector<std::string> four_interests{"Administration", "Project Management"};
		std::vector<std::string> one_tags{"Heat-Proof Construction", "Extreme Conditions"};
		std::vector<std::string> two_tags{"Backend Support"};
		User user_one("Coleus", 0, one_interests);
		User user_two("Oeno", 1, two_interests);
		User user_three("Ramie", 2, three_interests);
		User user_four("Yarrow", 3, four_interests);
		RegularPost post("Constructing Heat-Proof Protection", &user_one, one_tags, 0, "Heat-proof construction has long been a troubling problem. One of the chief issues is...");
		ReplyPost reply("Backend Materials Support", &user_two, two_tags, 1, &post, "As one of the experts on high-temperature metallurgy, I have long been fascinated by the prospect...");

		user_one.add_post(&post);
		user_two.add_post(&reply);
		post.add_like(&user_one);
		post.add_like(&user_three);
		reply.add_like(&user_two);
		reply.add_like(&user_three);
		reply.add_like(&user_one);
		reply.add_like(&user_four);
		std::cout << "The base popularity of this reply post is " << reply.compute_base_popularity() << ".\n";
	} else if (i == 29) {
		std::cout << "Testing ReplyPost::to_json\n";
		std::vector<std::string> one_interests{"Metallurgy", "Civil Engineering"};
		std::vector<std::string> two_interests{"Metallurgy", "Mining"};
		std::vector<std::string> three_interests{"Physics", "High-Energy Studies"};
		std::vector<std::string> four_interests{"Administration", "Project Management"};
		std::vector<std::string> one_tags{"Heat-Proof Construction", "Extreme Conditions"};
		std::vector<std::string> two_tags{"Backend Support"};
		User user_one("Coleus", 0, one_interests);
		User user_two("Oeno", 1, two_interests);
		User user_three("Ramie", 2, three_interests);
		User user_four("Yarrow", 3, four_interests);
		RegularPost post("Constructing Heat-Proof Protection", &user_one, one_tags, 0, "Heat-proof construction has long been a troubling problem. One of the chief issues is...");
		ReplyPost reply("Backend Materials Support", &user_two, two_tags, 1, &post, "As one of the experts on high-temperature metallurgy, I have long been fascinated by the prospect...");
		user_one.add_post(&post);
		user_two.add_post(&reply);
		post.add_like(&user_one);
		post.add_like(&user_three);
		reply.add_like(&user_two);
		reply.add_like(&user_three);
		reply.add_like(&user_one);
		reply.add_like(&user_four);

		std::cout << "The JSON representation of this reply post is:\n";
		std::cout << reply.to_json() << "\n";
	} else if (i == 30) {
		std::cout << "Testing ReplyPost::get_original\n";
		std::vector<std::string> one_interests{"Metallurgy", "Civil Engineering"};
		std::vector<std::string> two_interests{"Metallurgy", "Mining"};
		std::vector<std::string> three_interests{"Physics", "High-Energy Studies"};
		std::vector<std::string> four_interests{"Administration", "Project Management"};
		std::vector<std::string> one_tags{"Heat-Proof Construction", "Extreme Conditions"};
		std::vector<std::string> two_tags{"Backend Support"};
		User user_one("Coleus", 0, one_interests);
		User user_two("Oeno", 1, two_interests);
		User user_three("Ramie", 2, three_interests);
		User user_four("Yarrow", 3, four_interests);
		RegularPost post("Constructing Heat-Proof Protection", &user_one, one_tags, 0, "Heat-proof construction has long been a troubling problem. One of the chief issues is...");
		ReplyPost reply("Backend Materials Support", &user_two, two_tags, 1, &post, "As one of the experts on high-temperature metallurgy, I have long been fascinated by the prospect...");
		user_one.add_post(&post);
		user_two.add_post(&reply);
		post.add_like(&user_one);
		post.add_like(&user_three);
		reply.add_like(&user_two);
		reply.add_like(&user_three);
		reply.add_like(&user_one);
		reply.add_like(&user_four);
		std::cout << "The original post of the reply post is: " << reply.get_original() << ".\n";
	} else {
		std::cerr << "Impossible: Invalid test number for post tests?\n";
	}
}

void run_user_tests(int i) {
	if (i == 31) {
		std::cout << "Testing User::compute_popularity_from_posts\n";
		std::vector<std::string> one_interests{"Flight", "Teaching"};
		User user_one("Gossan", 0, one_interests);
		std::cout << "The post popularity of a user without posts is: " << user_one.compute_popularity_from_posts() << ".\n";
	} else if (i == 32) {
		std::cout << "Testing User::compute_popularity_from_posts\n";
		std::vector<std::string> one_interests{"Flight", "Teaching"};
		std::vector<std::string> two_interests{"Engineering", "Aerodynamics"};
		std::vector<std::string> three_interests{"Exploration", "Stunt Flying"};
		std::vector<std::string> four_interests{"Science", "Astronomy"};
		User user_one("Gossan", 0, one_interests);
		User user_two("Slate", 1, two_interests);
		User user_three("Feldspar", 2, three_interests);
		User user_four("Hornfels", 3, four_interests);

		std::vector<std::string> one_tags{"Flight Safety", "Origin Story"};
		std::vector<std::string> two_tags{"Teaching Log", "Training"};
		std::vector<std::string> three_tags{"Engineering"};
		std::vector<std::string> four_tags{"Science"};
		std::vector<uint8_t> media{0x66, 0x6c, 0x69, 0x67, 0x68, 0x74, 0x73, 0x61, 0x66, 0x65, 0x74, 0x79};
		RegularPost post_one("Flight Safety, A Retrospective", &user_one, one_tags, 0, "Flight safety, though often neglected in our little group, is crucial to ensure that we survive to create...");
		RegularPost post_two("The Role of Training Exercises", &user_one, two_tags, 1, "Training is essential in preventing issues that may arise during actual spaceflight, no matter how remote...", media);
		Repost post_three("Engineering the Obsoletion of Training", &user_two, three_tags, 2, &post_two);
		ReplyPost post_four("Scientific Training Methods", &user_four, four_tags, 3, &post_three, "While training is important, it is equally important to record the training process such that the methodology...");
		user_one.add_post(&post_one);
		user_one.add_post(&post_two);
		user_two.add_post(&post_three);
		user_four.add_post(&post_four);

		post_one.add_like(&user_one);
		post_one.add_like(&user_two);
		post_one.add_like(&user_three);
		post_one.add_like(&user_four);
		post_two.add_like(&user_one);
		post_two.add_like(&user_three);
		post_two.add_like(&user_four);
		post_three.add_like(&user_two);
		post_four.add_like(&user_one);
		post_four.add_like(&user_two);
		post_four.add_like(&user_four);

		std::cout << "The post popularity of user 1 is " << user_one.compute_popularity_from_posts() << ".\n";
		std::cout << "The post popularity of user 2 is " << user_two.compute_popularity_from_posts() << ".\n";
		std::cout << "The post popularity of user 3 is " << user_three.compute_popularity_from_posts() << ".\n";
		std::cout << "The post popularity of user 4 is " << user_four.compute_popularity_from_posts() << ".\n";
	} else if (i == 33) {
		std::cout << "Testing User::compute_total_popularity\n";
		std::vector<std::string> one_interests{"Flight", "Teaching"};
		User user_one("Gossan", 0, one_interests);
		std::cout << "The overall popularity of a user without posts is: " << user_one.compute_total_popularity() << ".\n";
	} else if (i == 34) {
		std::cout << "Testing User::compute_total_popularity\n";
		std::vector<std::string> one_interests{"Flight", "Teaching"};
		std::vector<std::string> two_interests{"Engineering", "Aerodynamics"};
		std::vector<std::string> three_interests{"Exploration", "Stunt Flying"};
		std::vector<std::string> four_interests{"Science", "Astronomy"};
		User user_one("Gossan", 0, one_interests);
		User user_two("Slate", 1, two_interests);
		User user_three("Feldspar", 2, three_interests);
		User user_four("Hornfels", 3, four_interests);

		std::vector<std::string> one_tags{"Flight Safety", "Origin Story"};
		std::vector<std::string> two_tags{"Teaching Log", "Training"};
		std::vector<std::string> three_tags{};
		std::vector<std::string> four_tags{};
		std::vector<uint8_t> media{};
		RegularPost post_one("Flight Safety, A Retrospective", &user_one, one_tags, 0, "Flight safety, though often neglected in our little group, is crucial to ensure that we survive to create...");
		RegularPost post_two("The Role of Training Exercises", &user_one, two_tags, 1, "Training is essential in preventing issues that may arise during actual spaceflight, no matter how remote...", media);
		Repost post_three("Engineering the Obsoletion of Training", &user_two, three_tags, 2, &post_two);
		ReplyPost post_four("Scientific Training Methods", &user_four, four_tags, 3, &post_three, "While training is important, it is equally important to record the training process such that the methodology...");
		user_one.add_post(&post_one);
		user_one.add_post(&post_two);
		user_two.add_post(&post_three);
		user_four.add_post(&post_four);

		post_one.add_like(&user_one);
		post_one.add_like(&user_two);
		post_one.add_like(&user_three);
		post_one.add_like(&user_four);
		post_two.add_like(&user_one);
		post_two.add_like(&user_three);
		post_two.add_like(&user_four);
		post_three.add_like(&user_two);
		post_four.add_like(&user_one);
		post_four.add_like(&user_two);
		post_four.add_like(&user_four);

		user_one.follow(&user_three);
		user_three.add_follower(&user_one);
		user_one.follow(&user_four);
		user_four.add_follower(&user_one);
		user_four.follow(&user_one);
		user_one.add_follower(&user_four);
		user_three.follow(&user_two);
		user_two.add_follower(&user_three);

		std::cout << "The total popularity of user 1 is " << user_one.compute_total_popularity() << ".\n";
		std::cout << "The total popularity of user 2 is " << user_two.compute_total_popularity() << ".\n";
		std::cout << "The total popularity of user 3 is " << user_three.compute_total_popularity() << ".\n";
		std::cout << "The total popularity of user 4 is " << user_four.compute_total_popularity() << ".\n";
	} else {
		std::cerr << "Impossible: Invalid test number for user tests?\n";
	}
}

void run_social_tests(int i) {
	if (i == 35) {
		std::cout << "Testing SocialMedia::SocialMedia\n";
		SocialMedia media;
	} else if (i == 36) {
		std::cout << "Testing SocialMedia::SocialMedia(const json&)\n";
		json j;
		std::vector<json> vec;
		j["users"] = vec;
		j["posts"] = vec;
		SocialMedia media(j);
	} else if (i == 37) {
		std::cout << "Testing SocialMedia::SocialMedia(const json&)\n";
		std::vector<std::string> one_interests{"Flight", "Teaching"};
		std::vector<std::string> two_interests{"Engineering", "Aerodynamics"};
		std::vector<std::string> three_interests{"Exploration", "Stunt Flying"};
		std::vector<std::string> four_interests{"Science", "Astronomy"};
		User user_one("Gossan", 0, one_interests);
		User user_two("Slate", 1, two_interests);
		User user_three("Feldspar", 2, three_interests);
		User user_four("Hornfels", 3, four_interests);
		user_one.follow(&user_three);
		user_three.add_follower(&user_one);
		user_one.follow(&user_four);
		user_four.add_follower(&user_one);
		user_four.follow(&user_one);
		user_one.add_follower(&user_four);
		user_three.follow(&user_two);
		user_two.add_follower(&user_three);

		std::vector<json> user_vec;
		std::vector<json> post_vec;
		user_vec.push_back(user_one.to_json());
		user_vec.push_back(user_two.to_json());
		user_vec.push_back(user_three.to_json());
		user_vec.push_back(user_four.to_json());

		json j;
		j["users"] = user_vec;
		j["posts"] = post_vec;
		SocialMedia media(j);
		std::cout << "The first user is " << ((media.get_user(0).get()->to_json() == user_one.to_json()) ? "equal" : "not equal")  << " after calling the constructor.\n";
		// std::cout << media.to_json()["users"] << std::endl << media.get_user(0).get()->to_json() << std::endl << user_one.to_json() << std::endl;
	} else if (i == 38) {
		std::cout << "Testing SocialMedia::SocialMedia(const json&)\n";
		std::vector<std::string> one_interests{"Flight", "Teaching"};
		std::vector<std::string> two_interests{"Engineering", "Aerodynamics"};
		std::vector<std::string> three_interests{"Exploration", "Stunt Flying"};
		std::vector<std::string> four_interests{"Science", "Astronomy"};
		User user_one("Gossan", 0, one_interests);
		User user_two("Slate", 1, two_interests);
		User user_three("Feldspar", 2, three_interests);
		User user_four("Hornfels", 3, four_interests);
		user_one.follow(&user_three);
		user_three.add_follower(&user_one);
		user_one.follow(&user_four);
		user_four.add_follower(&user_one);
		user_four.follow(&user_one);
		user_one.add_follower(&user_four);
		user_three.follow(&user_two);
		user_two.add_follower(&user_three);

		std::vector<std::string> one_tags{"Flight Safety", "Origin Story"};
		std::vector<std::string> two_tags{"Teaching Log", "Training"};
		std::vector<std::string> three_tags{"Engineering"};
		std::vector<std::string> four_tags{"Science"};
		std::vector<uint8_t> media_bytes{0x66, 0x6c, 0x69, 0x67, 0x68, 0x74, 0x73, 0x61, 0x66, 0x65, 0x74, 0x79};
		RegularPost post_one("Flight Safety, A Retrospective", &user_one, one_tags, 0, "Flight safety, though often neglected in our little group, is crucial to ensure that we survive to create...");
		RegularPost post_two("The Role of Training Exercises", &user_one, two_tags, 1, "Training is essential in preventing issues that may arise during actual spaceflight, no matter how remote...", media_bytes);
		Repost post_three("Engineering the Obsoletion of Training", &user_two, three_tags, 2, &post_two);

		std::vector<json> user_vec;
		std::vector<json> post_vec;
		user_vec.push_back(user_one.to_json());
		user_vec.push_back(user_two.to_json());
		user_vec.push_back(user_three.to_json());
		user_vec.push_back(user_four.to_json());
		post_vec.push_back(post_one.to_json());
		post_vec.push_back(post_two.to_json());
		post_vec.push_back(post_three.to_json());
		
		json j;
		j["users"] = user_vec;
		j["posts"] = post_vec;
		SocialMedia media(j);
		std::cout << "The first user is " << ((media.get_user(0).get()->to_json() == user_one.to_json()) ? "equal" : "not equal") << " after calling the constructor.\n";
		// std::cout << j["users"][1] << "\n" << media.get_user(1).get()->to_json() << "\n" << user_one.to_json() << std::endl;
		std::cout << "The first post is " << ((media.get_post(0).get()->to_json() == post_one.to_json()) ? "equal" : "not equal") << " after calling the constructor.\n";
	} else if (i == 39) {
		std::cout << "Testing SocialMedia::to_json\n";
		SocialMedia media;
		std::cout << media.to_json() << "\n";
	} else if (i == 40) {
		std::cout << "Testing SocialMedia::to_json\n";
		std::vector<std::string> one_interests{"Flight", "Teaching"};
		std::vector<std::string> two_interests{"Engineering", "Aerodynamics"};
		std::vector<std::string> three_interests{"Exploration", "Stunt Flying"};
		std::vector<std::string> four_interests{"Science", "Astronomy"};
		User user_one("Gossan", 0, one_interests);
		User user_two("Slate", 1, two_interests);
		User user_three("Feldspar", 2, three_interests);
		User user_four("Hornfels", 3, four_interests);
		user_one.follow(&user_three);
		user_three.add_follower(&user_one);
		user_one.follow(&user_four);
		user_four.add_follower(&user_one);
		user_four.follow(&user_one);
		user_one.add_follower(&user_four);
		user_three.follow(&user_two);
		user_two.add_follower(&user_three);

		std::vector<std::string> one_tags{"Flight Safety", "Origin Story"};
		std::vector<std::string> two_tags{"Teaching Log", "Training"};
		std::vector<std::string> three_tags{"Engineering"};
		std::vector<std::string> four_tags{"Science"};
		std::vector<uint8_t> media_bytes{0x66, 0x6c, 0x69, 0x67, 0x68, 0x74, 0x73, 0x61, 0x66, 0x65, 0x74, 0x79};
		RegularPost post_one("Flight Safety, A Retrospective", &user_one, one_tags, 0, "Flight safety, though often neglected in our little group, is crucial to ensure that we survive to create...");
		RegularPost post_two("The Role of Training Exercises", &user_one, two_tags, 1, "Training is essential in preventing issues that may arise during actual spaceflight, no matter how remote...", media_bytes);
		Repost post_three("Engineering the Obsoletion of Training", &user_two, three_tags, 2, &post_two);

		std::vector<json> user_vec;
		std::vector<json> post_vec;
		user_vec.push_back(user_one.to_json());
		user_vec.push_back(user_two.to_json());
		user_vec.push_back(user_three.to_json());
		user_vec.push_back(user_four.to_json());
		post_vec.push_back(post_one.to_json());
		post_vec.push_back(post_two.to_json());
		post_vec.push_back(post_three.to_json());
		
		json j;
		j["users"] = user_vec;
		j["posts"] = post_vec;
		SocialMedia media(j);
		std::cout << media.to_json() << "\n";
	} else if (i == 41) {
		std::cout << "Testing SocialMedia::has_user(int) / SocialMedia::has_user(const std::string&) / SocialMedia::create_user / SocialMedia::get_user\n";
		SocialMedia media;
		std::cout << "The user Melorae " << (media.has_user("Melorae") ? "exists" : "does not exist") << ".\n"; 
		std::cout << "The user with ID 100 " << (media.has_user(100) ? "exists" : "does not exist") << ".\n";
	} else if (i == 42) {
		std::cout << "Testing SocialMedia::has_user(int) / SocialMedia::has_user(const std::string&) / SocialMedia::create_user / SocialMedia::get_user\n";
		SocialMedia media;
		std::vector<std::string> interests{"Biology"};
		media.create_user("Melorae", interests);
		std::cout << "The user Melorae " << (media.has_user("Melorae") ? "exists" : "does not exist") << ".\n"; 
		std::cout << "The user with ID 0 " << (media.has_user(0) ? "exists" : "does not exist") << ".\n";
		std::cout << "The user Melorae " << (media.get_user("Melorae").has_value() ? "can be retrieved" : "cannot be retrieved") << ".\n";
	} else if (i == 43) {
		std::cout << "Testing SocialMedia::has_user(int) / SocialMedia::has_user(const std::string&) / SocialMedia::create_user / SocialMedia::get_user\n";
		SocialMedia media;
		std::vector<std::string> interests{"Biology"};
		media.create_user("Melorae", interests);
		try {
			media.create_user("Melorae", interests);
		} catch(const std::invalid_argument& ex) {
			std::cout << "Cannot create duplicate user.\n";
		}
	} else if (i == 44) {
		std::cout << "Testing SocialMedia::add_post / SocialMedia::delete_post / SocialMedia::get_post\n";
		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> one_tags{"Spaceflight", "Orbital Mechanics"};
		std::vector<std::string> two_tags{"Cool Stuff", "Engineering"};
		User* user_one = media.create_user("Slate", one_interests);
		User* user_two = media.create_user("Cassava", two_interests);
		Post* post_one = new RegularPost("Generating Orbital Lift for Large Subcomponents", user_two, one_tags, media.next_post_id(),"This paper presents a novel use of local weather phenomena in generating...");
		media.add_post(post_one);
		Post* post_two = new Repost("Interesting Use of Weather", user_one, two_tags, media.next_post_id(), post_one);
		media.add_post(post_two);
		std::cout << "The post with ID 0 " << (media.get_post(0).has_value() ? "exists" : "does not exist") << ".\n";
	} else if (i == 45) {
		std::cout << "Testing SocialMedia::add_post / SocialMedia::delete_post / SocialMedia::get_post\n";		
		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> one_tags{"Spaceflight", "Orbital Mechanics"};
		std::vector<std::string> two_tags{"Cool Stuff", "Engineering"};
		User* user_one = media.create_user("Slate", one_interests);
		User* user_two = media.create_user("Cassava", two_interests);
		Post* post_one = new RegularPost("Generating Orbital Lift for Large Subcomponents", user_two, one_tags, media.next_post_id(),"This paper presents a novel use of local weather phenomena in generating...");
		media.add_post(post_one);
		Post* post_two = new Repost("Interesting Use of Weather", user_one, two_tags, media.next_post_id(), post_one);
		media.add_post(post_two);
		std::cout << "The post with ID 0 " << (media.get_post(0).has_value() ? "exists" : "does not exist") << ".\n";
		media.delete_post(0);
		std::cout << "The post with ID 0 " << (media.get_post(0).has_value() ? "exists" : "does not exist") << ".\n";
	} else if (i == 46) {
		std::cout << "Testing SocialMedia::recommend_accounts\n";
		SocialMedia media;
		std::vector<std::string> one_interests{"Spaceflight", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		User* user_one = media.create_user("Slate", one_interests);
		media.create_user("Cassava", two_interests);
		std::vector<User*> accounts = media.recommend_accounts(user_one);
		std::cout << "The number of accounts followed is " << accounts.size() << ".\n";
		std::cout << "The following accounts are recommended:\n";
		for (User* u : accounts) {
			std::cout << u->get_name() << "\n";
		}
	} else if (i == 47) {
		std::cout << "Testing SocialMedia::recommend_accounts\n";
		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		User* user_one = media.create_user("Slate", one_interests);
		media.create_user("Cassava", two_interests);
		std::vector<User*> accounts = media.recommend_accounts(user_one);
		std::cout << "The number of accounts followed is " << accounts.size() << ".\n";
		std::cout << "The following accounts are recommended:\n";
		for (User* u : accounts) {
			std::cout << u->get_name() << "\n";
		}
	} else if (i == 48) {
		std::cout << "Testing SocialMedia::recommend_accounts\n";
		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> three_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> four_interests{"Philosophy"};
		std::vector<std::string> five_interests{"Engineering", "Power Delivery"};
		User* user_one = media.create_user("Slate", one_interests);
		User* user_two = media.create_user("Cassava", two_interests);
		User* user_three = media.create_user("Poke", three_interests);
		User* user_four = media.create_user("Solanum", four_interests);
		media.create_user("Avens", five_interests);

		user_one->follow(user_two);
		user_two->add_follower(user_one);
		
		user_two->follow(user_three);
		user_three->add_follower(user_two);

		user_two->follow(user_four);
		user_four->add_follower(user_two);

		std::vector<User*> accounts = media.recommend_accounts(user_one);
		std::cout << "The number of accounts followed is " << accounts.size() << ".\n";
		std::cout << "The following accounts are recommended:\n";
		for (User* u : accounts) {
			std::cout << u->get_name() << "\n";
		}
	} else if (i == 49) {
		std::cout << "Testing SocialMedia::show_interest_feed\n";
		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> three_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> four_interests{"Philosophy"};
		std::vector<std::string> five_interests{"Engineering", "Power Delivery"};
		User* user_one = media.create_user("Slate", one_interests);
		User* user_two = media.create_user("Cassava", two_interests);
		User* user_three = media.create_user("Poke", three_interests);
		User* user_four = media.create_user("Solanum", four_interests);
		media.create_user("Avens", five_interests);

		user_one->follow(user_two);
		user_two->add_follower(user_one);	
		user_two->follow(user_three);
		user_three->add_follower(user_two);
		user_two->follow(user_four);
		user_four->add_follower(user_two);
		
		std::vector<Post*> posts = media.show_interest_feed(user_one);
		std::cout << "The number of posts in the feed is " << posts.size() << ".\n";
		std::cout << "The posts are:\n";
		for (Post* p : posts) {
			std::cout << p->get_title() << "\n";
		}
	} else if (i == 50) {
		std::cout << "Testing SocialMedia::show_interest_feed\n";
		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> three_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> four_interests{"Philosophy"};
		std::vector<std::string> five_interests{"Engineering", "Power Delivery"};
		User* user_one = media.create_user("Slate", one_interests);
		User* user_two = media.create_user("Cassava", two_interests);
		User* user_three = media.create_user("Poke", three_interests);
		User* user_four = media.create_user("Solanum", four_interests);
		media.create_user("Avens", five_interests);

		user_one->follow(user_two);
		user_two->add_follower(user_one);	
		user_two->follow(user_three);
		user_three->add_follower(user_two);
		user_two->follow(user_four);
		user_four->add_follower(user_two);

		std::vector<std::string> one_tags{"Philosophy"};
		std::vector<std::string> two_tags{"Power Delivery", "Physics"};
		std::vector<std::string> three_tags{"Orbital Mechanics", "Engineering"};
		std::vector<std::string> four_tags{"Modular Engineering"};
		
		Post* post_one = new RegularPost("Is the universe evil?", user_four, one_tags, media.next_post_id(), "As a child, I considered such unknowns sinister. Now I understand...");
		user_four->add_post(post_one);
		media.add_post(post_one);

		Post* post_two = new RegularPost("Power Delivery in Dynamic Systems", user_two, two_tags, media.next_post_id(), "Kinetic power deliver in zero-gravity is a tricky problem, due to the forces involved which are not regularly seen...");
		user_two->add_post(post_two);
		media.add_post(post_two);

		Post* post_three = new Repost("Orbital Power Delivery", user_three, three_tags, media.next_post_id(), post_two);
		user_three->add_post(post_three);
		media.add_post(post_three);

		Post* post_four = new ReplyPost("Modularize your Power Supplies", user_one, four_tags, media.next_post_id(), post_two, "This is why you should modularize your power delivery systems so that...");
		user_one->add_post(post_four);
		media.add_post(post_four);

		std::vector<Post*> posts = media.show_interest_feed(user_one);
		std::cout << "The number of posts in the feed is " << posts.size() << ".\n";
		std::cout << "The posts are:\n";
		for (Post* p : posts) {
			std::cout << p->get_title() << "\n";
		}
	} else if (i == 51) {
		std::cout << "Testing SocialMedia::show_interest_feed\n";
		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> three_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> four_interests{"Philosophy"};
		std::vector<std::string> five_interests{"Engineering", "Power Delivery"};
		User* user_one = media.create_user("Slate", one_interests);
		User* user_two = media.create_user("Cassava", two_interests);
		User* user_three = media.create_user("Poke", three_interests);
		User* user_four = media.create_user("Solanum", four_interests);
		media.create_user("Avens", five_interests);

		user_one->follow(user_two);
		user_two->add_follower(user_one);	
		user_two->follow(user_three);
		user_three->add_follower(user_two);
		user_two->follow(user_four);
		user_four->add_follower(user_two);

		std::vector<std::string> one_tags{"Philosophy"};
		std::vector<std::string> two_tags{"Engineering", "Physics"};
		std::vector<std::string> three_tags{"Orbital Mechanics", "Engineering"};
		std::vector<std::string> four_tags{"Engineering"};
		
		Post* post_one = new RegularPost("Is the universe evil?", user_four, one_tags, media.next_post_id(), "As a child, I considered such unknowns sinister. Now I understand...");
		user_four->add_post(post_one);
		media.add_post(post_one);

		Post* post_two = new RegularPost("Power Delivery in Dynamic Systems", user_two, two_tags, media.next_post_id(), "Kinetic power deliver in zero-gravity is a tricky problem, due to the forces involved which are not regularly seen...");
		user_two->add_post(post_two);
		media.add_post(post_two);

		Post* post_three = new Repost("Orbital Power Delivery", user_three, three_tags, media.next_post_id(), post_two);
		user_three->add_post(post_three);
		media.add_post(post_three);

		Post* post_four = new ReplyPost("Modularize your Power Supplies", user_one, four_tags, media.next_post_id(), post_two, "This is why you should modularize your power delivery systems so that...");
		user_one->add_post(post_four);
		media.add_post(post_four);

		std::vector<Post*> posts = media.show_interest_feed(user_one);
		std::cout << "The number of posts in the feed is " << posts.size() << ".\n";
		std::cout << "The posts are:\n";
		for (Post* p : posts) {
			std::cout << p->get_title() << "\n";
		}

	} else if (i == 52) {
		std::cout << "Testing SocialMedia::show_following_feed\n";

		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> three_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> four_interests{"Philosophy"};
		std::vector<std::string> five_interests{"Engineering", "Power Delivery"};
		User* user_one = media.create_user("Slate", one_interests);
		User* user_two = media.create_user("Cassava", two_interests);
		User* user_three = media.create_user("Poke", three_interests);
		User* user_four = media.create_user("Solanum", four_interests);
		media.create_user("Avens", five_interests);

		user_one->follow(user_two);
		user_two->add_follower(user_one);	
		user_two->follow(user_three);
		user_three->add_follower(user_two);
		user_two->follow(user_four);
		user_four->add_follower(user_two);
		
		std::vector<Post*> posts = media.show_following_feed(user_one);
		std::cout << "The number of posts in the feed is " << posts.size() << ".\n";
		std::cout << "The posts are:\n";
		for (Post* p : posts) {
			std::cout << p->get_title() << "\n";
		}
	} else if (i == 53) {
		std::cout << "Testing SocialMedia::show_following_feed\n";
		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> three_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> four_interests{"Philosophy"};
		std::vector<std::string> five_interests{"Engineering", "Power Delivery"};
		User* user_one = media.create_user("Slate", one_interests);
		User* user_two = media.create_user("Cassava", two_interests);
		User* user_three = media.create_user("Poke", three_interests);
		User* user_four = media.create_user("Solanum", four_interests);
		media.create_user("Avens", five_interests);

		user_one->follow(user_two);
		user_two->add_follower(user_one);	
		user_two->follow(user_three);
		user_three->add_follower(user_two);
		user_two->follow(user_four);
		user_four->add_follower(user_two);

		std::vector<std::string> one_tags{"Philosophy"};
		std::vector<std::string> two_tags{"Engineering", "Physics"};
		std::vector<std::string> three_tags{"Orbital Mechanics", "Engineering"};
		std::vector<std::string> four_tags{"Engineering"};
		
		Post* post_one = new RegularPost("Is the universe evil?", user_four, one_tags, media.next_post_id(), "As a child, I considered such unknowns sinister. Now I understand...");
		user_four->add_post(post_one);
		media.add_post(post_one);

		Post* post_two = new RegularPost("Power Delivery in Dynamic Systems", user_two, two_tags, media.next_post_id(), "Kinetic power deliver in zero-gravity is a tricky problem, due to the forces involved which are not regularly seen...");
		user_two->add_post(post_two);
		media.add_post(post_two);

		Post* post_three = new Repost("Orbital Power Delivery", user_three, three_tags, media.next_post_id(), post_two);
		user_three->add_post(post_three);
		media.add_post(post_three);

		Post* post_four = new ReplyPost("Modularize your Power Supplies", user_one, four_tags, media.next_post_id(), post_two, "This is why you should modularize your power delivery systems so that...");
		user_one->add_post(post_four);
		media.add_post(post_four);

		// std::cout << media.to_json()["posts"] << std::endl;
		std::vector<Post*> posts = media.show_following_feed(user_one);
		std::cout << "The number of posts in the feed is " << posts.size() << ".\n";
		std::cout << "The posts are:\n";
		for (Post* p : posts) {
			std::cout << p->get_title() << "\n";
		}
	} else if (i == 54) {
		std::cout << "Testing SocialMedia::show_following_feed\n";
		
		SocialMedia media;
		std::vector<std::string> one_interests{"Engineering", "Explosions"};
		std::vector<std::string> two_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> three_interests{"Engineering", "Orbital Mechanics"};
		std::vector<std::string> four_interests{"Philosophy"};
		std::vector<std::string> five_interests{"Engineering", "Power Delivery"};
		User* user_one = media.create_user("Slate", one_interests);
		User* user_two = media.create_user("Cassava", two_interests);
		User* user_three = media.create_user("Poke", three_interests);
		User* user_four = media.create_user("Solanum", four_interests);
		media.create_user("Avens", five_interests);

		user_one->follow(user_two);
		user_one->block(user_four);
		user_two->add_follower(user_one);	
		user_two->follow(user_three);
		user_three->add_follower(user_two);
		user_two->follow(user_four);
		user_four->add_follower(user_two);

		std::vector<std::string> one_tags{"Philosophy"};
		std::vector<std::string> two_tags{"Engineering", "Physics"};
		std::vector<std::string> three_tags{"Orbital Mechanics", "Engineering"};
		std::vector<std::string> four_tags{"Engineering"};
		
		Post* post_one = new RegularPost("Is the universe evil?", user_four, one_tags, media.next_post_id(), "As a child, I considered such unknowns sinister. Now I understand...");
		user_four->add_post(post_one);
		media.add_post(post_one);

		Post* post_two = new RegularPost("Power Delivery in Dynamic Systems", user_two, two_tags, media.next_post_id(), "Kinetic power deliver in zero-gravity is a tricky problem, due to the forces involved which are not regularly seen...");
		user_two->add_post(post_two);
		media.add_post(post_two);

		Post* post_three = new Repost("Orbital Power Delivery", user_three, three_tags, media.next_post_id(), post_two);
		user_three->add_post(post_three);
		media.add_post(post_three);

		Post* post_four = new ReplyPost("Modularize your Power Supplies", user_one, four_tags, media.next_post_id(), post_two, "This is why you should modularize your power delivery systems so that...");
		user_one->add_post(post_four);
		media.add_post(post_four);

		std::vector<Post*> posts = media.show_following_feed(user_one);
		std::cout << "The number of posts in the feed is " << posts.size() << ".\n";
		std::cout << "The posts are:\n";
		for (Post* p : posts) {
			std::cout << p->get_title() << "\n";
		}

	} else {
		std::cerr << "Impossible: Invalid test number for social tests?\n";
	}
}

void run_test(int i) {
	if (i <= 5) {
		run_util_tests(i);
	} else if (i <= 30) {
		run_post_tests(i);
	} else if (i <= 34) {
		run_user_tests(i);
	} else if (i <= 54) {
		run_social_tests(i);
	} else {
		std::cout << "Test case does not exist!\n";
	}
}

int main() {
	std::cout << "Enter a nonzero positive integer to run the corresponding test.\n";
	std::cout << "Enter 0 to use the social media frontend.\n";
	std::cout << ">> ";

	int in;
	std::cin >> in;
	if (in > 0) {
		run_test(in);
	} else if (in == 0) {
		std::cout << "Please enter a path to the social media state (pass None for no state): \n";
		std::cout << ">> ";
		std::string path;
		std::cin >> path;
		if (path == "None") {
			json j;
			std::vector<json> vec;
			j["users"] = vec;
			j["posts"] = vec;
			login(j);
		} else {
			std::ifstream json_file(path);
			json j = json::parse(json_file);
			login(j);
		}
	} else {
		std::cout << "Invalid input. Exiting.\n";
	}
	return 0;
}
