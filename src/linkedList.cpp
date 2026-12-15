#include <iostream>
#include <string.h>
#include "artist.hpp"
#include "linkedList.hpp"

LinkedList::LinkedList() : head(nullptr), size(0) {}

LinkedList::~LinkedList() {
    while(head) {
        Node* temp = head;
        head = head->next;
        delete temp->data;
        delete temp;
    }
}

Artist* LinkedList::addArtist(std::string value) {
    if (value.empty()) {
        std::cerr << "Error: Passed blank name\n";
        return nullptr;
    }
    // duplicates, move to main loop instead of looping twice. this is 2n complexity
    Node* current = head;
    while (current) {
        if (current->data->getName() == value) {
            std::cerr << "Error: Name already exists\n";
            return nullptr;
        }
        current = current->next;
    }
    Artist* temp = new Artist();
    temp->addName(value);
    Node* newNode = new Node(temp);
    // empty list?
    if (!head) {
        head = newNode;
        size += 1;
        return temp;
    }
    // insert before head
    else if (value < head->data->getName()) {
        newNode->next = head;
        head = newNode;
        size += 1;
        return temp;
    }
    // insert at middle or end
    else {
        current = head;
        while (current->next && current->next->data->getName() < value) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
        size += 1;
        return temp;
    }
    return nullptr;
}

bool LinkedList::removeArtist(std::string value) {
    if (!head) {
        std::cerr << "Error with LinkedList::removeData(): Head is null\n";
        return -1;
    }
    Node* current = head;
    Node* prev = NULL;
    while(current) {
        if(value == current->data->getName()) {
            if(prev) {
                prev->next = current->next;
            } else {
                head = current->next;
            }
            delete current->data;
            delete current;
            size -= 1;
            return true;
        }
        prev = current;
        current = current->next;
    }
    std::cerr << "Error in LinkedList::removeData(): Cannot find passed value\n";
    return false;
}   

Artist* LinkedList::getArtist (std::string value) {
    Node* current = head;
    while (current) {
        if (current->data->getName() == value) {
            return current->data;
        }
        current = current->next;
    }
    return nullptr;
}

Artist* LinkedList::getArtistByIndex(int index) {
    if (index < 0 || index >= size) {
        return nullptr;
    }
    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->data;
}

int LinkedList::getSize(void) {
    return size;
}

// current does nothing. lol again
void LinkedList::printList() const {
    /*
    Node* current = head;
    if(!head || !head->data) {
        std::cout << "\n";
        std::cerr << "Error with LinkedList::printList(): List is null\n";
        std::cout << "\n";
        return;
    } 
    std::cout << "\n";
    std::cout << "|-----------------------------------|\n";
    while (current && current->data) {
        current->data->printArtist();
        current = current->next;
    }
    std::cout << "\n";
    */
}