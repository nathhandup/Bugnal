#ifndef ARTIST_HPP
#define ARTIST_HPP

#include <string>
#include <vector>
#include "albums.hpp"

/* Artist class posesses artist name & vector of strings 
   representing albums listened to from said artist */
class Artist {
private:
    // Name of artist
    std::string name;
    // Description
    std::string description;
    // change to album class
    Albums albums;
    // score
    int score;
public:
    // constructor
    Artist();
    // deconstructor
    ~Artist();
    // Adds line as a name of Artist struct
    bool addName(const std::string line);
    // Modifies description, returns t/f if modified
    bool addDescription(std::string line);
    // returns name of Artist
    const std::string& getName(void) const;
    // return description of Artist
    const std::string& getDescription(void) const;
    // return score
    const int& getScore(void) const;
    // does Artist have this name?
    bool equal(const std::string line) const;
    // determines if Artist A (given artist) belongs before artist B
    // alphabetically. returns true or false
    bool before(const Artist& B) const;
    // returns Albums class of Artist
    Albums& getAlbums();
    const Albums& getAlbums() const;
    // adds line as album name to ArtistInfo struct
    bool addAlbum(const std::string line);
    // add score, returns true if modified false if the same score was present
    bool addScore(const int i);
    // remove album
    bool removeAlbum(const std::string line);
};


#endif