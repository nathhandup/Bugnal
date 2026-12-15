#ifndef ALBUMS_HPP
#define ALBUMS_HPP

#include <string>
#include <vector>

struct Album {
    // name of album
    std::string name;
    // description of album
    std::string description;
    // score of album?
    int score;
    // to do - add implementation for songs class
};

class Albums {
private:
    // list of albums
    std::vector<Album> albums;
public:
    // Constructor
    Albums();
    // Deconstructor
    ~Albums();
    // find album in class of albums, returns index of vector array that album is at
    // return -1 if not found
    int findAlbum(std::string name);
    // add album to class of albums
    // false if album already exists, true if added 
    bool addAlbum(std::string name);
    // add description to album
    // -1 if not found
    bool addDescription(std::string name, std::string desc);
    // add score to album
    // false if album not found
    bool addScore(std::string name, int s);
    // remove album from class of albums
    // false if album not found to remove, true if removed
    bool removeAlbum(std::string name);
    // returns vector of Albums
    std::vector<Album>& Albums::getAlbums(void);
    const std::vector<Album>& getAlbums(void) const;
};

#endif