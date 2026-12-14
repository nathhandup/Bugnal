
#include "saveFeatures.hpp"
#include "linkedList.hpp"
#include "artist.hpp"

bool saveInt(const int& i, std::ofstream& out) {
    out.write(reinterpret_cast<const char*>(&i), sizeof(i));
    return static_cast<bool>(out);
}

bool saveString(const std::string& s, std::ofstream& out) {
    size_t size = s.size(); // length in bytes
    out.write(reinterpret_cast<const char*>(&size), sizeof(size)); // write length
    out.write(s.data(), size);
    return static_cast<bool>(out);
}

bool saveVectorOfStrings(const std::vector<std::string>& v, std::ofstream& out) {
    size_t vector_length = v.size();
    out.write(reinterpret_cast<const char*>(&vector_length), sizeof(vector_length));
    for(int i = 0; i < (int)vector_length; i++) {
        if(!saveString(v[i], out)) { return false; }
    }
    return static_cast<bool>(out);
}

bool saveAlbums(const Albums& a, std::ofstream& out) {
    const auto& list = a.getAlbums();

    int size = static_cast<int>(list.size());
    if (!saveInt(size, out)) {
        return false;
    }
    for (const auto& album : list) {
        if (!saveString(album.name, out)) {
            return false;
        }
        if (!saveString(album.description, out)) {
            return false;
        }
        if (!saveInt(album.score, out)) {
            return false;
        }
    }
    return static_cast<bool>(out);
}

bool saveArtist(const Artist& a, std::ofstream& out) {
    if (!saveString(a.getName(), out)) {
        return false;
    }
    if (!saveString(a.getDescription(), out)) {
        return false;
    }
    if (!saveAlbums(a.getAlbums(), out)) {
        return false;
    }
    if (!saveInt(a.getScore(), out)) {
        return false;
    }
    return static_cast<bool>(out);
}

bool saveList(LinkedList* list) {
    std::ofstream out("file.dat", std::ios::binary);
    if(!out) return 0;

    if (!saveInt(list->size, out)) {
        return false;
    }

    Node* iterator = list->head;
    for(int i = 0; i < static_cast<int>(list->size); i++) {
        if (!saveArtist(*(iterator->data), out)) {
            return false;
        }
        iterator = iterator->next;
    }

    return static_cast<bool>(out);
}
