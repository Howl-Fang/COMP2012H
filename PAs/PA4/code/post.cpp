#include <iostream>

#include "post.h"

// Write your code here!
Post::Post(const std::string& title, User* const creator, const std::vector<std::string>& tags, int id):
     title(title),
     creator(creator),
     tags(tags),
     id(id)
{}
// liked.clear();

Post::~Post(){}

const std::string& Post::get_title() const{
     return title;
}

User* Post::get_creator() const{
     return creator;
}

const std::vector<std::string>& Post::get_tags() const{
     return tags;
}

int Post::get_id() const{
     return id;
}

void Post::add_like(User* const user){
     if(user == nullptr) return;
     if(std::find(liked.begin(), liked.end(), user) != liked.end()) return;
     liked.emplace_back(user);
}

void Post::remove_like(User* const user){
     // liked.erase(user);
     // std::remove(liked.begin(), liked.end(), user);

     std::vector<User*>::const_iterator temp = std::find(liked.begin(), liked.end(), user);
     if(temp != liked.end()){
          liked.erase(temp);
     }
}

bool Post::has_liked(User* const user) const{
     return std::find(liked.begin(), liked.end(), user) != liked.end();
}

int Post::get_likes() const{
     return liked.size();
}

double Post::compute_overall_popularity() const{
     double base_popularity = compute_base_popularity();
     double user_popularity = creator->compute_total_popularity();
     // double user_popularity = creator->compute_popularity_from_posts();

     return 0.7 * base_popularity + 0.3 * user_popularity;
}

json Post::to_json() const{
     json result;

     std::vector<int> liked_id;
     liked_id.reserve(liked.size());
     for(User* it : liked) liked_id.push_back(it->get_id());

     // result.push_back(std::pair("title", title));
     // result.push_back(std::pair("creator", creator->get_id()));
     // result.push_back(std::pair("liked", liked_id));
     // result.push_back(std::pair("tags", tags));
     // result.push_back(std::pair("id", id));
     result["title"] = title;
     result["creator"] = creator->get_id();
     result["liked"] = liked_id;
     result["tags"] = tags;
     result["id"] = id;

     return result;
}

Option<Post*> Post::get_original() const{
     return Option<Post*>();
}

// RegularPost::RegularPost(const std::string& title, User* const creator,
//                          const std::vector<std::string>& tags, int id,
//                          const std::string& content):
//      Post(title, creator, tags, id),
//      content(content)
// {}

// RegularPost::RegularPost(const std::string& title, User* const creator,
//                          const std::vector<std::string>& tags, int id,
//                          const std::string& content, const std::vector<uint8_t>& media):
//      // RegularPost(title, creator, tags, id, content),
//      RegularPost(title, creator, tags, id, content)
//      // media(media)
// {this->media = media;}

RegularPost::RegularPost(const std::string& title, User* const creator,
                         const std::vector<std::string>& tags, int id,
                         const std::string& content):
     RegularPost(title, creator, tags, id, content, {})
{}

RegularPost::RegularPost(const std::string& title, User* const creator,
                         const std::vector<std::string>& tags, int id,
                         const std::string& content, const std::vector<uint8_t>& media):
     Post(title, creator, tags, id),
     content(content),
     media(media)
{}

void RegularPost::display() const{
     std::string mediaOutput;
     if(media.empty()) mediaOutput = "None";
     else mediaOutput = to_base64(media);
     mediaOutput = mediaOutput.substr(0, std::min<int>(30, mediaOutput.size()));

     std::cout << "Title:\t" << get_title() << std::endl;
     std::cout << "Text:\t" << content << std::endl;
     std::cout << "Media:\t" << mediaOutput << std::endl;
     std::cout << "Liked by: " << get_likes() << " people" << std::endl;
}

double RegularPost::compute_base_popularity() const{
     double popularity = get_likes();
     if(not media.empty()) popularity *= 1.2;
     return popularity;
}

json RegularPost::to_json() const{
     json result = Post::to_json();

     // result.push_back(std::pair("content", content));
     // result.push_back(std::pair("media", to_base64(media)));
     // result.push_back(std::pair("type", "regular"));
     result["content"] = content;
     result["media"] = to_base64(media);
     result["type"] = "regular";

     return result;
}

Repost::Repost(const std::string& title, User* const creator,
               const std::vector<std::string>& tags, int id, Post* original):
     Post(title, creator, tags, id),
     original(original)
{}

void Repost::display() const{
     std::cout << "Title:\t" << get_title() << std::endl;
     std::cout << "Reposts:\t" << original->get_title() << std::endl;
     std::cout << "Liked by: " << get_likes() << " people" << std::endl;
}

double Repost::compute_base_popularity() const{
     return 0.2 * original->compute_base_popularity() + get_likes();
}

json Repost::to_json() const{
     json result = Post::to_json();

     // result.push_back(std::pair("original", original->get_id()));
     // result.push_back(std::pair("type", "repost"));
     result["original"] = original->get_id();
     result["type"] = "repost";

     return result;
}

Option<Post*> Repost::get_original() const{
     if(original == nullptr) return Post::get_original();
     return Option<Post*>(original);
}

ReplyPost::ReplyPost(const std::string& title, User* const creator,
                     const std::vector<std::string>& tags, int id, Post* original,
                     const std::string& reply_text):
     Post(title, creator, tags, id),
     original(original),
     reply_text(reply_text)
{}

void ReplyPost::display() const{
     std::cout << "Title:\t" << get_title() << std::endl;
     std::cout << "Reposts:\t" << original->get_title() << std::endl;
     std::cout << "Reply:\t" << reply_text << std::endl;
     std::cout << "Liked by: " << get_likes() << " people" << std::endl;
}

double ReplyPost::compute_base_popularity() const{
     double popularity;

     popularity = get_likes();
     popularity += 0.2 * original->compute_base_popularity();
     popularity *= 1.1;

     return popularity;
}

json ReplyPost::to_json() const{
     json result = Post::to_json();

     // result.push_back(std::pair("original", original->get_id()));
     // result.push_back(std::pair("reply_text", reply_text));
     // result.push_back(std::pair("type", "replypost"));
     result["original"] = original->get_id();
     result["reply_text"] = reply_text;
     result["type"] = "reply";

     return result;
}

Option<Post*> ReplyPost::get_original() const{
     return Option<Post*>(original);
}