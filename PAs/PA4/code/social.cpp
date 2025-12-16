#include <iostream>
#include <unordered_map>
#include <deque>
#include <cmath>

#include "social.h"

// Write your code here!

SocialMedia::SocialMedia(){}

template <class T>
inline bool vector_has(const std::vector<T>& vec, const T& item){
     // if(std::find(vec.begin(), vec.end(), item) == vec.end()) return false;
     // return true;
     return std::find(vec.begin(), vec.end(), item) != vec.end();
}

SocialMedia::SocialMedia(const json& j){
     // for(json usr : j["users"]){}

     // create user items;
     for(json usr : j["users"]){
     // for(json usr : *j.find("users")){ // find returns the iter of the element, end() if not found
          std::string name = usr["name"];
          int id = usr["id"];
          std::vector<std::string> interests = usr["interests"];
          User* newUsr = new User(name, id, interests);
          users.emplace_back(newUsr);
     }
     
     for(json usr : j["users"]){
          User* this_usr = get_user((int)usr["id"]).get();
          std::vector<int> blocked_id = usr["blocked"];
          // std::cout << usr["following"] << std::endl;
		std::vector<int> following_id = usr["following"];
		std::vector<int> followers_id = usr["followers"];

          for(User* it_usr : users){
               // add user to vectors if found.
               // if(std::find(blocked_id.begin(), blocked_id.end(), it_usr->get_id()) != blocked_id.end()) it_usr->block(it_usr);
               // if(std::find(following_id.begin(), following_id.end(), it_usr->get_id()) != following_id.end()) it_usr->follow(it_usr);
               // if(std::find(followers_id.begin(), followers_id.end(), it_usr->get_id()) != followers_id.end()) it_usr->add_follower(it_usr);
               if(vector_has(blocked_id, it_usr->get_id())) this_usr->block(it_usr);
               if(vector_has(following_id, it_usr->get_id())) this_usr->follow(it_usr);
               if(vector_has(followers_id, it_usr->get_id())) this_usr->add_follower(it_usr);
          }
     }

     for(json pst : j["posts"]){
          Post* newPost = nullptr;
          User* creator = nullptr;
          for(User* it_usr : users){
               if(pst["creator"] == it_usr->get_id()){
                    // it_usr->add_post(newPost);
                    creator = it_usr;
                    break;
               }
          }
          
          std::string postType = pst["type"], title = pst["title"];
          int post_id = pst["id"];
          std::vector<std::string> tags = pst["tags"];
          
          if(postType == "regular"){
               std::string content = pst["content"];
               std::vector<uint8_t> media = from_base64(pst["media"]);
               newPost = new RegularPost(title, creator, tags, post_id, content, media);
          }else if(postType == "repost"){
               int original_id = pst["original"];
               Post* original = nullptr;
               for(Post* it_post : posts){
                    if(it_post->get_id() == original_id){
                         original = it_post;
                         break;
                    }
               }

               // Option ori = original;
               newPost = new Repost(title, creator, tags, post_id, original);
          }else if(postType == "reply"){
               int original_id = pst["original"];
               Post* original = nullptr;
               for(Post* it_post : posts){
                    if(it_post->get_id() == original_id){
                         original = it_post;
                         break;
                    }
               }

               std::string reply_text = pst["reply_text"];

               newPost = new ReplyPost(title, creator, tags, post_id, original, reply_text);
          }

          // if(newPost == nullptr) throw std::invalid_argument("Invalid post type.");
          if(newPost == nullptr) continue;
          // creator->add_post(newPost);
          for(json usr : j["users"]){
               std::vector<int> post_ids = usr["posts"];
               if(vector_has(post_ids, post_id)){
                    for(User* it_usr : users){
                         if(it_usr->get_id() == usr["id"]) it_usr->add_post(newPost);
                    }
               }
          }
          
          std::vector<int> liked_id = pst["liked"];
          std::vector<User*> liked;
          liked.reserve(liked_id.size());
          for(int id : liked_id){
               for(User* it_usr : users){
                    if(it_usr->get_id() == id){
                         newPost->add_like(it_usr);
                    }
               }
          }

          posts.emplace_back(newPost);
     }
}

SocialMedia::~SocialMedia(){
     for(User* it : users) delete it;
     for(Post* it : posts) delete it;
}

json SocialMedia::to_json() const{
     json result;
     
     if(posts.empty()) result["posts"] = std::vector<json>();
     for(Post* it_post : posts){
          result["posts"].push_back(it_post->to_json());
     }
     
     if(users.empty()) result["users"] = std::vector<json>();
     for(User* it_usr : users){
          result["users"].push_back(it_usr->to_json());
     }

     return result;
}

bool SocialMedia::has_user(const std::string& name) const{
     for(User* user : users){
          if(user->get_name() == name) return true;
     }
     return false;
}

bool SocialMedia::has_user(int id) const{
     for(User* user : users){
          if(user->get_id() == id) return true;
     }
     return false;
}

User* SocialMedia::create_user(const std::string& user_name,
                               const std::vector<std::string>& interests){
     // if exits
     for(User* usr : users) if(usr->get_name() == user_name) throw std::invalid_argument("User name already exists");
     
     int id = users.empty() ? 0 : users.back()->get_id()+1;
     User* newUsr = new User(user_name, id, interests);
     users.push_back(newUsr);
     return newUsr;
}

Option<User*> SocialMedia::get_user(const std::string& name) const{
     // Option<User*> theUser;

     // for(User* usr : users){
     //      if(usr->get_name() == name){
     //           theUser = Option<User*>(usr);
     //      }
     // }

     // return theUser;

     // Option<User*> theUser;

     for(User* usr : users){
          if(usr->get_name() == name){
               return Option<User*>(usr);
          }
     }

     return Option<User*>();
}

Option<User*> SocialMedia::get_user(int user_id) const{
     for(User* usr : users){
          if(usr->get_id() == user_id){
               return Option<User*>(usr);
          }
     }

     return Option<User*>();
}

int SocialMedia::next_post_id() const{
     return posts.empty() ? 0 : posts.back()->get_id()+1;
}

// void SocialMedia::addPost(Post* const post);
void SocialMedia::add_post(Post* const post){
     // if(std::find(posts.begin(), posts.end(), post) != posts.end()) posts.push_back(post);
     if(!vector_has(posts, post)) posts.push_back(post);
}

// // void SocialMedia::deletePost(Post* const post);
// void SocialMedia::delete_post(int post_id){
//      // for(Post* it_post : posts) if(it_post->get_id() == post_id){
//      //      posts.
//      // }
//      for(std::vector<Post*>::iterator iter = posts.begin(); iter != posts.end(); iter++){
//           Post* currentPost = *iter;
//           if(currentPost->get_id() == post_id){

//                // check if there are posts refering this post
//                for(Post* it_post : posts){
//                     if(it_post->get_original().has_value()){
//                          int iter_id = it_post->get_original().get()->get_id();
//                          if(iter_id == post_id) delete_post(it_post->get_id());
//                     }
//                }

//                posts.erase(iter);
//                delete currentPost;
//                // delete_post(post_id);
//                break;
//           }
//      }
// }

void delete_post_rec(int toDelete, std::vector<Post*>& posts, std::vector<Post*>& deleteVec){
     for(Post* iter : posts){
          if(iter->get_id() == toDelete){
               if(vector_has(deleteVec, iter)) break;
               deleteVec.emplace_back(iter);

               for(Post* it_post : posts){
                    if(it_post->get_original().has_value()){
                         int iter_id = it_post->get_original().get()->get_id();
                         if(iter_id == toDelete) delete_post_rec(it_post->get_id(), posts, deleteVec);
                    }
               }
          }
     }
}

void SocialMedia::delete_post(int post_id){
     std::vector<Post*> delVec;
     delete_post_rec(post_id, posts, delVec);
     for(std::vector<Post*>::iterator iter = posts.begin(); iter != posts.end();){
          if(vector_has(delVec, *iter)){
               delete *iter;
               iter = posts.erase(iter);
          }else iter++;
     }
}

Option<Post*> SocialMedia::get_post(int post_id) const{
     for(Post* it_post : posts) if(it_post->get_id() == post_id) return Option<Post*>(it_post);
     return Option<Post*>();
}

template <class T, class U>
std::vector<int> sort_vector(std::vector<T>& toSort, std::vector<U>& sortBase, bool decending = true){
     if(toSort.size() != sortBase.size()) throw std::invalid_argument("Size not match for sorting.");
     // int size = toSort.size();
     std::vector<int> seq;
     seq.reserve(toSort.size());
     // for(int i=0; i<toSort.size(); i++) seq.emplace_back(i);
     for(int i=toSort.size()-1; i>=0; i--) seq.emplace_back(i);

     // for(typename std::vector<T>::iterator iter = toSort.begin(); iter != toSort.end(); iter++){
     for(int i=toSort.size()-1; i>=0; i--){
          bool swapped = false;
          
          for(int j=0; j<i; j++){
               // if(sortBase[j] == sortBase[j+1]) continue;

               if(decending ? sortBase[j] < sortBase[j+1] : sortBase[j] > sortBase[j+1]){
                    std::swap(toSort[j], toSort[j+1]);
                    std::swap(sortBase[j], sortBase[j+1]);
                    std::swap(seq[j], seq[j+1]);
                    swapped = true;
               }
          }

          if(not swapped) break;
     }
     return seq;
}

template <class Q, class W, class E>
void sort_vector(std::vector<Q>& toSort, std::vector<W>& Base, std::vector<E>& secondBase, bool decending1 = true, bool decending2 = false){
     std::vector<int> seq1, seq2;
     for(int i=toSort.size()-1; i>=0; i--) seq2.emplace_back(i);
     seq1 = sort_vector(toSort, secondBase, decending2);
     sort_vector(seq2, seq1);
     sort_vector(Base, seq2);
     sort_vector(toSort, Base, decending1);
}

template <class T>
void cut_vector(std::vector<T>& vec, int number_of_keep = 10){
     number_of_keep = std::min(number_of_keep, (int)vec.size());
     vec.erase(vec.begin()+number_of_keep, vec.end());
}

template <class T>
// recursively run BFS search on given vector, returns least depth.
int BFS(const std::vector<T>& vec, const std::vector<T>& (*way_down)(const T&),
// int BFS(std::vector<T> vec, const std::vector<T>& (*way_down)(const T&),
          const T& match, int max_depth = 120, int current_depth = 0){
     current_depth++;
     // if(current_depth >= max_depth) throw std::out_of_range("Too deep.");
     if(current_depth >= max_depth) return max_depth;
     if(vec.empty()) return max_depth;
     // if(current_depth >= max_depth) return -1;
     // for(T iter : vec){
     //      if(iter == match) return current_depth;
     // }
     if(vector_has(vec, match)) return current_depth;
     std::vector<T> vec_next;
     for(T iter : vec){
          vec_next.insert(vec_next.end(), way_down(iter).begin(), way_down(iter).end());
     }
     return BFS(vec_next, way_down, match, max_depth, current_depth);
}
// int BFS(const std::vector<User*> vec, const std::vector<User*> (*way_down)(User*const),
//           User*const match, int max_depth = 100, int current_depth = 0){
//      current_depth++;
//      if(current_depth >= max_depth) throw std::out_of_range("Too deep.");
//      // for(T iter : vec){
//      //      if(iter == match) return current_depth;
//      // }
//      if(vector_has(vec, match)) return current_depth;
//      std::vector<User*> vec_next;
//      for(User* iter : vec){
//           vec_next.insert(vec_next.end(), way_down(iter).begin(), way_down(iter).end());
//      }
//      return BFS(vec_next, way_down, match, max_depth, current_depth);
// }

template <class T>
int BFS(std::vector<T>& history, const T& match, const std::vector<T>& (*way_down)(const T&),
          int max_depth = 120, int current_depth = 0, int start = 0){
          //const T* const begin_with = nullptr
     current_depth++;
     if(current_depth >= max_depth) return max_depth;
     // int start = history.size() - 1;
     // std::vector<T> temp_vec;
     // // if(begin_with != nullptr) temp_vec = way_down(begin_with);
     // // else temp_vec.insert(temp_vec.end(), );
     // temp_vec.insert(temp_vec.end(), );
     // for(T it : temp_vec){
     //      if(vector_has(history, it)) continue;
     //      if(it == match) return current_depth;
     //      history.emplace_back(it);
     // }
     for(int i=start; i<history.size(); i++){
          // std::cout << match->get_id() << " " << history[i]->get_id() << std::endl;
          if(match == history[i]) return current_depth;
     }
     int prevSize = history.size();
     for(int i=start; i<history.size(); i++){
          std::vector<T> temp_vec = way_down(history[i]);
          // std::cout << temp_vec.size() << std::endl;
          for(T iter : temp_vec){
               if(vector_has(history, iter)) continue;
               history.emplace_back(iter);
          }
     }
     if(start >= history.size()) return max_depth;
     // return BFS(history, match, way_down, max_depth, current_depth, history.size());
     return BFS(history, match, way_down, max_depth, current_depth, prevSize);
}

const std::vector<User*>& user_following(User* const& usr){return usr->get_following();}

std::vector<User*> SocialMedia::recommend_accounts(User* const user) const{
     const int max_recommmend = 10;
     std::vector<std::string> userName;
     std::vector<User*> filteredUsers;
     std::vector<double> relevance;

     for(User* it_usr : users){
          if(it_usr == user) continue;
          if(user->is_following(it_usr)) continue;
          if(user->is_blocked(it_usr)) continue;
          if(it_usr->is_blocked(user)) continue;
          
          // std::cout << it_usr->get_id() << std::endl;
          double k, m, relev;
          // k = 1 + BFS(it_usr->get_following(), user_following, user);
          std::vector<User*> temp = user->get_following();
          k = 1 + BFS(temp, it_usr, user_following);
          m = it_usr->is_following(user) ? 2 : 1;
          relev = 3 * pow(0.8, k - 1) * m;
          // std::cout << "part1 " << k << "\n" << relev << std::endl;
          if(relev <= 1e-10) continue;

          filteredUsers.emplace_back(it_usr);
          userName.emplace_back(it_usr->get_name());
          relevance.emplace_back(relev);
     }

     if(filteredUsers.size() < max_recommmend){
          // userName.clear(); relevance.clear(); filteredUsers.clear();
          for(User* it_usr : users){
               if(it_usr == user) continue;
               if(user->is_following(it_usr)) continue;
               if(user->is_blocked(it_usr)) continue;
               if(it_usr->is_blocked(user)) continue;
               // what if same user is added more than once?
               if(vector_has(filteredUsers, it_usr)) continue;

               double relev = cosine_sim(user->get_interests(), it_usr->get_interests());
               if(relev <= 1e-6) continue;

               userName.emplace_back(it_usr->get_name());
               filteredUsers.emplace_back(it_usr);
               relevance.emplace_back(relev);
          }
     }

     // for(User* itu:filteredUsers) std::cout << itu->get_name() << std::endl;
     // for(double it:relevance) std::cout << it << std::endl;
     // // keep in same order
     // std::vector<int> seq = sort_vector(filteredUsers, userName, false);
     // for(int it:seq) std::cout << it << std::endl;
     // sort_vector(relevance, seq);
     // for(User* itu:filteredUsers) std::cout << itu->get_name() << std::endl;
     // for(double it:relevance) std::cout << it << std::endl;
     // sort_vector(filteredUsers, relevance);
     // for(User* itu:filteredUsers) std::cout << itu->get_name() << std::endl;
     // for(double it:relevance) std::cout << it << std::endl;
     sort_vector(filteredUsers, relevance, userName);
     cut_vector(filteredUsers);
     return filteredUsers;
}

template <class T>
inline bool have_intersection(const std::vector<T>& vec1, const std::vector<T>& vec2){
     for(T iter : vec1){
          if(vector_has(vec2, iter)) return true;
     }
     return false;
}

std::vector<Post*> SocialMedia::show_interest_feed(User* const user) const{
     std::vector<Post*> filteredPosts;
     std::vector<double> overallPopularity;
     std::vector<double> postID;

     for(Post* it_post : posts){
          // blocked cases
          // if(vector_has(user->get_blocked(), it_post->get_creator()))
          if(user->is_blocked(it_post->get_creator())) continue;
          if(it_post->get_original().has_value() && user->is_blocked(it_post->get_original().get()->get_creator())) continue;
          if(vector_has(filteredPosts, it_post)) continue;

          if(have_intersection(it_post->get_tags(), user->get_interests())){
               filteredPosts.emplace_back(it_post);
               overallPopularity.emplace_back(it_post->compute_overall_popularity());
               postID.emplace_back(it_post->get_id());
          }
     }

     // keep in same order
     // for(auto q : postID) std::cout << q << std::endl;
     // std::vector<int> seq = sort_vector(filteredPosts, postID, false);
     // sort_vector(overallPopularity, seq);
     // sort_vector(filteredPosts, overallPopularity);
     sort_vector(filteredPosts, overallPopularity, postID);
     cut_vector(filteredPosts);

     return filteredPosts;
}

std::vector<Post*> SocialMedia::show_following_feed(User* const user) const{
     std::vector<Post*> searchedPosts;
     std::vector<double> overallPopularity;
     std::vector<int> postID;

     auto add_list = [&searchedPosts, &overallPopularity, &postID, user](User* const usr) -> void {
          for(Post* pst : usr->get_posts()){
               if(vector_has(postID, pst->get_id())) continue;
               if(user->is_blocked(pst->get_creator())) continue;
               if(pst->get_original().has_value() && user->is_blocked(pst->get_original().get()->get_creator())) continue;

               searchedPosts.emplace_back(pst);
               overallPopularity.emplace_back(pst->compute_overall_popularity());
               postID.emplace_back(pst->get_id());
          }
     };

     for(User* fol_1 : user->get_following()){
          for(User* fol_2 : fol_1->get_following()){
               for(User* fol_3 : fol_2->get_following()){
                    add_list(fol_3);
               }
               add_list(fol_2);
          }
          add_list(fol_1);
     }
     // add_list(user);
     // std::cout << postID.size() << std::endl;

     // std::vector<int> seq = sort_vector(searchedPosts, postID, false);
     // sort_vector(overallPopularity, seq);
     // sort_vector(searchedPosts, overallPopularity);
     sort_vector(searchedPosts, overallPopularity, postID);

     return searchedPosts;
}