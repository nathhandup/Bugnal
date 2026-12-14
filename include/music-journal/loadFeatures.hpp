#ifndef LOADFEATURES_HPP
#define LOADFEATURES_HPP

#include <string>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <vector>
#include "linkedList.hpp"
#include "dLinkedList.hpp"
#include "artist.hpp"
#include "albums.hpp"

//
bool loadInt(int& i, std::ifstream& in);
//
// Loads entire string from .bin file into s
bool loadString(std::string& s, std::ifstream& in);
// Loads vector of strings into v, calls loadString
bool loadVectorOfStrings(std::vector<std::string>& v, std::ifstream& in);
// 
bool loadAlbums(Albums& a, std::ifstream& in);
// 
bool loadArtist(Artist& a, std::ifstream& in);
// Loads entire LinkedList struct and returns pointer to it
bool loadList(LinkedList* list);

#endif