#ifndef SAVEFEATURES_HPP
#define SAVEFEATURES_HPP

#include <string>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <vector>
#include "linkedList.hpp"
#include "DlinkedList.hpp"
#include "artist.hpp"
#include "albums.hpp"

// saves int as a straight up int.
bool saveInt(const int& i, std::ofstream& out);
// Saves string formatted properly in .bin file
// Format:
// size_t size, byte length of string
// writes string data to the file, length of size
// returns state
bool saveString(const std::string& s, std::ofstream& out);
// Saves an entire vector of strings, calls saveString
// Format:
// size_t vector_length byte length of vector
// saves vector_length amount of strings. uses saveString
// returns state
bool saveVectorOfStrings(const std::vector<std::string>& v, std::ofstream& out);
// saves artist in an as expected format
bool saveArtist(const Artist& a, std::ofstream& out);
// saves albums in an as expected format
bool saveAlbums(const Artist& a, std::ofstream& out);
// Saves LinkedList structure, calls helper functions in module
bool saveList(struct LinkedList* list);

#endif