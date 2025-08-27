// search_settings.h
#ifndef SEARCH_SETTINGS_H
#define SEARCH_SETTINGS_H

#include <string>
using namespace std;

// Struct to store various settings
struct SearchSettings {
	string caseSensitive;
	string andOrSearch;
	string ranking;

	// Default settings
	SearchSettings() : caseSensitive("OFF"), andOrSearch("AND"), ranking("OFF") {}
};

#endif