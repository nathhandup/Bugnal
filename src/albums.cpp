#include "albums.hpp"

Albums::Albums(void) : albums() {}

Albums::~Albums(void) {}

int Albums::findAlbum(std::string name) {
    int inc = 0;
    for (const auto& album : albums) {
        if (album.name == name) { return inc; }
        inc += 1;
    }
    return -1;
}

bool Albums::addAlbum(std::string name) {
    int indexFound = findAlbum(name);
    if (indexFound >= 0) { return false; }
    struct Album A;
    A.name = name;
    albums.push_back(A);
    return true;
}

bool Albums::addDescription(std::string name, std::string desc) {
    int indexFound = findAlbum(name);
    if (indexFound < 0) { return false; }
    struct Album& A = albums[indexFound];
    A.description = desc;
    return true;
}

bool Albums::addScore(std::string name, int s) {
    int indexFound = findAlbum(name);
    if (indexFound < 0) { return false; }
    struct Album& A = albums[indexFound];
    A.score = s;
    return true;
}

bool Albums::removeAlbum(std::string name) {
    int indexFound = findAlbum(name);
    if (indexFound < 0) { return false; }
    albums.erase(albums.begin() + indexFound);
    return true;
}

std::vector<Album>& Albums::getAlbums(void) {
    return albums;
}

const std::vector<Album>& Albums::getAlbums(void) const {
    return albums;
}

