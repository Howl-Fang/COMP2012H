#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <list>
#include <string>

class Playlist {
  private:
    int id;
	  std::list<std::string> history_stack;
	  std::list<std::string>::iterator current_status;

  public:
    Playlist(int id);
    ~Playlist();
    int get_id() const;
    void add_track(const std::string& update_mssage);
    void undo();
    void redo();
};

#endif
