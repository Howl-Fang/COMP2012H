#include "spotify.h"
#include <iostream>

Spotify::Spotify() {
	std::cout << "Spotify: You have launched a Spotify app.\n";
}

Spotify::~Spotify() {
    for (Playlist* p : playlists) {
        delete p;
    }
}

// Write your code here!

Playlist* Spotify::create_playlist(){
    playlists.emplace_back(new Playlist(playlists.size()));
    // ???? id will be messed up
    return playlists.back();
}

void Spotify::delete_playlist(Playlist* playlist){
    // for(std::vector<Playlist>::iterator item : playlists){
    //     if(item == playlist){
    //         playlists.erase(item);
    //     }
    // }
    for(int i=0; i<playlists.size(); i++){
        if(playlists[i] == playlist){
            playlists.erase(playlists.begin() + i);
            delete playlist; // not sure if correct
            return;
        }
    }
}

Playlist* Spotify::get_playlist(int id){
    if(id < 0 || id >= playlists.size()) return nullptr;
    return playlists[id];
}