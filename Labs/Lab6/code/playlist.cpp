#include "playlist.h"
#include <iostream>

Playlist::Playlist(int id) : id(id) {
    history_stack.push_back("The playlist is set as empty.");
    current_status = history_stack.begin();
	std::cout << "Playlist " << id << " Create: Let's jam!\n";
}

Playlist::~Playlist() {
	std::cout << "Playlist " << id << " Delete: Goodbye tunes :\n";
}

int Playlist::get_id() const { return id; }

// Write your code here!

void Playlist::add_track(const std::string& update_message){
    // history_stack.clear();
    // if(current_status == nullptr)
    history_stack.erase(std::next(current_status), history_stack.end());
    // history_stack.emplace_back(*current_status);
    history_stack.emplace_back(update_message);
    current_status = history_stack.end();
    current_status--;
}

void Playlist::undo(){
    if(current_status == history_stack.begin()){
        std::cout << "There is no more to undo!" << std::endl;
        return;
    }

    current_status--;
    // std::string temp = *current_status == "" || *current_status == "The playlist is set as empty." ? "nullptr" : *current_status;
    std::string temp = *current_status;
    if (*current_status == "" || *current_status == "The playlist is set as empty."){
        temp = "nullptr";
    }
    std::cout << "The current status is: " << temp << std::endl;
}

void Playlist::redo(){
    if(current_status == std::prev(history_stack.end())){
        std::cout << "There is no more to redo!" << std::endl;
        return;
    }

    current_status++;
    // std::string temp = *current_status == "" ? "nullptr" : *current_status;
    std::string temp = *current_status;
    if (*current_status == "" || *current_status == "The playlist is set as empty."){
        temp = "nullptr";
    }
    std::cout << "The current status is: " << temp << std::endl;

}