#ifndef LINKEDLIST_HPP
#define LINKEDLIST_HPP
#include "artist.hpp"

/* Node structure for linked list of ArtistInfo structures */
struct Node {
    // artist 
    Artist* data;
    // next node
    Node* next;
    // constructor
    Node() : data(nullptr), next(nullptr) {}
    Node(Artist* val) : data(val), next(nullptr) {};
};

class LinkedList {
public:
    // Head node with all other nodes stored within
    Node* head;
    // size of linked list
    int size;
    // Constructor
    LinkedList();
    // Deconstructor
    ~LinkedList();
    // Pushes value to linked list and preserves ordering
    Artist* addArtist(std::string value);
    // Removes value and returns true if successful, false otherwise
    bool removeArtist(std::string value);
    // Pulls data that matches value, returns null if not found
    Artist* getArtist(std::string value);
    // gets artist at given index, must be < size value of class
    Artist* getArtistByIndex(int index);
    // get size
    int getSize(void);
    // Prints entire linked list
    void printList() const;
};

#endif