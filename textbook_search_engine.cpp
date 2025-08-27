// textbook_search_engine.cpp
#include "textbook_search_engine.h"
#include "search_settings.h"
#include "search_result.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

// Function to print the menu
void printSettings(const SearchSettings& settings) {
	cout << "Textbook Search Engine\n";
	cout << "Instructions: Enter 1, 2, or 3 to change your search settings. Or, enter a keyword to search for.\n";
	cout << "\t 1 - Toggle case sensitive search (currently " << settings.caseSensitive << ")\n";
	cout << "\t 2 - Toggle AND/OR search (currently " << settings.andOrSearch << ")\n";
	cout << "\t 3 - Toggle Ranking with OR search (currently " << settings.ranking << ")\n";
	cout << "\t 4 - Exit\n";
}

// Function to change the settings
void changeSetting(string userSetting, SearchSettings& settings) {
	// Change setting 1
	if (userSetting == "1") {
		if (settings.caseSensitive == "OFF") { settings.caseSensitive = "ON"; }
		else { settings.caseSensitive = "OFF"; }
	}
	// Change setting 2
	else if (userSetting == "2") {
		if (settings.andOrSearch == "AND") { settings.andOrSearch = "OR"; }
		else { settings.andOrSearch = "AND"; }
	}
	// Change setting 3
	else if (userSetting == "3") {
		if (settings.ranking == "OFF") { settings.ranking = "ON"; }
		else { settings.ranking = "OFF"; }
	}
}

// Function to convert uppercase to lowercase
string convertToLowercase(const string& origString) {
	string newString = origString;

	for (char& c : newString) {
		if (c >= 'A' && c <= 'Z') { // If c is uppercase,
			// Find the difference between c and uppercase 'A'
			// (This is the distance between the character and uppercase 'A')
			// And add that distance to lowercase 'a' to find the lowercase equivalent of c
			c = (c - 'A') + 'a';
		}
	}
	return newString;
}

// Function to search for keywords in a line of text and return a vector of matching lines
vector<SearchResult> searchFile(const string& fileName, vector<string>& keywords, const SearchSettings& settings) {

	vector<SearchResult> results; // Results to return
	ifstream file(fileName);	  // File to read
	string line;				  // String to store each line from the file

	// Check that the file is open
	if (!file) {
		cout << "Unable to open file.\n";
		return results; // If the file failed to open, return empty results
	}

	while (getline(file, line)) { // Get each line from the file

		string lineToCompare = line; // Copy of the original line that we can edit to be lower case (if case sensitive is off) while still maintaining the original line

		// If case sensitive is off, convert both the line and the keywords to lowercase.
		if (settings.caseSensitive == "OFF") {
			lineToCompare = convertToLowercase(line);

			for (string& keyword : keywords) {
				keyword = convertToLowercase(keyword);
			}
		}

		int matchCount = 0;

		for (string keyword : keywords) {	  // For each keyword,
			if (lineToCompare.find(keyword) != string::npos) { // Check if the keyword is found in the line.
				++matchCount;						  // If so, increment matchCount.
			}
		}

		if (matchCount > 0) { // Continue if any keywords are found (matchCount > 0).

			// Store the line and the number of keywords found in that line.
			SearchResult result;
			result.line = line;
			result.matchCount = matchCount;

			if (settings.andOrSearch == "OR") { // 'OR search' will count results where any keyword is found.
				results.push_back(result);
			}
			else if (settings.andOrSearch == "AND") { // 'AND search' will only count results where all keywords are found.
				if (matchCount == keywords.size()) {
					results.push_back(result);
				}
			}

		}
	}

	file.close();

	// Sort the results through ranking
	if (settings.ranking == "ON") {
		// sort them (add this TODO)
	}

	return results;
}

void displaySearchResults(const vector<SearchResult>& results) {
	for (int i = 0; i < results.size(); ++i) {
		cout << results.at(i).line << "\n";
	}

	if (results.size() == 0) {
		cout << "No results found.\n";
	}

	cout << "\nFinished displaying results.\n\n";
}