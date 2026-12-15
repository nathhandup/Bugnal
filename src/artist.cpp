#include "artist.hpp"
#include <vector>
#include <string>
#include <iostream>

Artist::Artist() : name(""), description(""), albums() {}

Artist::~Artist() {
    return;
}

bool Artist::addName(const std::string line) {
    int val = 0;
    if(name == "") {
        name = line;
        val = 1;
    } 
    return val;
}

bool Artist::addDescription(std::string line) {
    description = line;
    return true;
}

bool Artist::addAlbum(const std::string line) {
    return albums.addAlbum(line);
}

bool Artist::addScore(const int i) {
    int temp = score;
    score = i;
    return temp == i;
}

bool Artist::equal(const std::string line) const{
    if(name == "") { 
        std::cerr << "Error in equal: No name to compare\n";
        return -1;
    }
    if(line == name) {
        return 1;
    }
    return 0;
}

bool Artist::before(const Artist& B) const{
    if (name == "") return true;     // treat null as "before" anything
    if (B.name == "") return false;    // nothing comes before null
    return name < B.name;
}

bool Artist::removeAlbum(const std::string line) {
    return albums.removeAlbum(line);
}   

const std::string& Artist::getName(void) const{
    return name;
}

const std::string& Artist::getDescription(void) const {
    return description;
}

const int& Artist::getScore(void) const {
    return score;
}

Albums& Artist::getAlbums(void) {
    return albums;
}

const Albums& Artist::getAlbums() const {
    return albums;
}
