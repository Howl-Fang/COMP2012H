#include "spotify.h"
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main() {
    Spotify s;
    string line;
    while (getline(cin, line)) {
        istringstream iss(line);
        string cmd;
        iss >> cmd;
        if (cmd == "CREATE") {
            s.create_playlist();
        } else if (cmd == "ADD") {
            int id;
            iss >> id;
            string message;
            getline(iss, message);
            if (!message.empty() && message[0] == ' ') {
                message = message.substr(1);
            }
            Playlist* p = s.get_playlist(id);
            if (p) {
                cout << "Playlist " << id << " Add: " << message << endl;
                p->add_track(message);
            }
        } else if (cmd == "UNDO") {
            int id;
            iss >> id;
            Playlist* p = s.get_playlist(id);
            if (p)
                p->undo();
        } else if (cmd == "REDO") {
            int id;
            iss >> id;
            Playlist* p = s.get_playlist(id);
            if (p)
                p->redo();
        } else if (cmd == "DELETE") {
            int id;
            iss >> id;
            Playlist* p = s.get_playlist(id);
            if (p)
                s.delete_playlist(p);
        } else if (cmd == "EXIT") {
            break;
        } else {
            std::cout << "Invalid command! Please try again.\n";
        }
    }
    return 0;
}