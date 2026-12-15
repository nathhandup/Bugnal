#include <iostream>
#include <string.h>
#include "artist.hpp"
#include "linkedList.hpp"

LinkedList::LinkedList() : head(NULL), size(0) {}

LinkedList::~LinkedList() {
    while(head) {
        Node* temp = head;
        head = head->next;
        delete temp->data;
        delete temp;
    }
}

Artist* LinkedList::addArtist(std::string value) {
    if(value == "") {
        std::cerr << "Error with LinkedList::pushData(): Passed blank name\n";
        return 0;
    }
    // Case 1: empty list
    if (head == NULL) {
        Artist* temp = new Artist();
        temp->addName(value);
        head = new Node(temp);
        size += 1;
        return NULL;
    }

    // Case 2: new node should go before the head
    if (value < head->data->getName()) {
        if(value == head->data->getName()) {
            std::cerr << "Error in LinkedList::pushData(): Name Already Exits\n";
            return 0;
        }
        Artist* temp = new Artist();
        temp->addName(value);
        Node* newNode = new Node(temp);
        newNode->next = head;
        head = newNode;
        size += 1;
        return temp;
    }

    // Case 3: find proper place to insert in the middle or at end
    Node* current = head;
    while (current->next && !(value < current->next->data->getName())) {
        current = current->next;
    }
    if(value == current->data->getName()) {
        std::cerr << "Error in LinkedList::pushData(): Name Already Exits\n";
        return 0;
    }
    Artist* temp = new Artist();
    temp->addName(value);
    Node* newNode = new Node(temp);
    newNode->next = current->next;
    current->next = newNode;
    size += 1;
    return temp;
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
    if(!head) {
        std::cerr << "Error in LinkedList::pullData(): Head Null\n";
    }
    Node* current = head;
    while(current) {
        if(current->data->getName() == value) {
            return current->data;
        }
        current = current->next;
    }
    std::cerr << "Error in LinkedList::pullData(): Could not find specified\n";
    return NULL;
}

Artist* LinkedList::getArtistByIndex(int index) {
    Node* iterator = head;
    if (index >= size || size == 0 || index < 0) { return nullptr; }
    while (index > 0) {
        iterator = iterator->next;
        index -= 1;
    }
    return iterator->data;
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