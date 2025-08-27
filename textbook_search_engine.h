// textbook_search_engine.h
#ifndef TEXTBOOK_SEARCH_ENGINE_H
#define TEXTBOOK_SEARCH_ENGINE_H

#include <string>
#include <vector>
#include "search_settings.h"
#include "search_result.h"
using namespace std;

vector<string> splitString(const string& str);
void printSettings(const SearchSettings& settings);
void changeSetting(string userSetting, SearchSettings& settings);
string convertToLowercase(const string& origString);
vector<SearchResult> searchFile(const string& fileName, vector<string>& keywords, const SearchSettings& settings);
void displaySearchResults(const vector<SearchResult>& results);

#endif