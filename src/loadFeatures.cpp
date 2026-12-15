#include "loadFeatures.hpp"

bool loadInt(int& i, std::ifstream& in) {
    in.read(reinterpret_cast<char*>(&i), sizeof(i));
    return static_cast<bool>(in);
}

bool loadString(std::string& s, std::ifstream& in) {
    size_t size;
    in.read(reinterpret_cast<char*>(&size), sizeof(size));
    if (!in || size > 10000) {
        return false;
    }
    s.resize(size);
    in.read(s.data(), size);
    return static_cast<bool>(in);
}

bool loadVectorOfStrings(std::vector<std::string>& v, std::ifstream& in) {
    size_t vector_length;

    in.read(
        reinterpret_cast<char*>(&vector_length),
        sizeof(vector_length)
    );

    if (!in) {
        return false;
    }

    v.resize(vector_length);

    for (size_t i = 0; i < vector_length; i++) {
        if (!loadString(v[i], in)) {
            return false;
        }
    }

    return true;
}

bool loadAlbums(Albums& a, std::ifstream& in) {
    int size;

    if (!loadInt(size, in) || size < 0) {
        return false;
    }

    for (int i = 0; i < size; i++) {
        std::string name;
        std::string description;
        int score;

        if (!loadString(name, in)) {
            return false;
        }

        if (!loadString(description, in)) {
            return false;
        }

        if (!loadInt(score, in)) {
            return false;
        }

        if (!a.addAlbum(name)) {
            return false;
        }

        if (!a.addDescription(name, description)) {
            return false;
        }

        if (!a.addScore(name, score)) {
            return false;
        }
    }

    return true;
}

bool loadArtist(Artist& a, std::ifstream& in) {
    std::string name;
    std::string description;
    int score;

    if (!loadString(name, in)) {
        return false;
    }

    if (!loadString(description, in)) {
        return false;
    }

    if (!loadAlbums(a.getAlbums(), in)) {
        return false;
    }

    if (!loadInt(score, in)) {
        return false;
    }

    a.addName(name);
    a.addDescription(description);
    a.addScore(score);

    return true;
}

bool loadList(LinkedList* list) {
    std::ifstream in("file.dat", std::ios::binary);

    if (!in || list == nullptr) {
        return false;
    }

    int size;

    if (!loadInt(size, in) || size < 0) {
        return false;
    }

    for (int i = 0; i < size; i++) {

        Artist* artist = new Artist();

        if (!loadArtist(*artist, in)) {
            delete artist;
            return false;
        }

        Node* newNode = new Node(artist);

        if (list->head == nullptr) {
            list->head = newNode;
        }
        else {
            Node* iterator = list->head;

            while (iterator->next != nullptr) {
                iterator = iterator->next;
            }

            iterator->next = newNode;
        }

        list->size++;
    }

    return static_cast<bool>(in);
}

