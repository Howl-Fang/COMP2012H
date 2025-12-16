#ifndef SPOTIFY_H
#define SPOTIFY_H

#include "playlist.h"
#include <vector>

class Spotify {
  private:
    std::vector<Playlist*> playlists;

  public:
    Spotify();
    ~Spotify();
    Playlist* create_playlist();
    void delete_playlist(Playlist* playlist);
    Playlist* get_playlist(int id);
};

#endif
