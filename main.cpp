#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include "textbook_search_engine.h" // Contains the functions for the search engine.
using namespace std;

// Function to split a string into a vector of words used in Textbook Search Engine
vector<string> splitString(const string& str) {
	vector<string> words;
	stringstream ss(str);
	string word;
	while (ss >> word) {
		words.push_back(word);
	}
	return words;
}

int main() {

	// Textbook Search Engine -------------------------------------------------------------------------------------------------

	SearchSettings settings; // This struct stores the user's chosen search settings.
	string userInput; // The user can input a number to change their search settings.
	string fileName = "Textbooks.txt"; // The program will search through Textbooks.txt.

	// Print out the current settings and allow the user to input a number to change their settings.
	printSettings(settings);
	cout << "Your Input > ";
	getline(cin, userInput);
	cout << "\n";

	// Keep allowing the user to change the settings or perform a search as long as their input is not 4 (which means exit).
	while (userInput != "4") {
		// Change a setting if user input is 1, 2, or 3
		if ((userInput == "1") || (userInput == "2") || (userInput == "3")) {
			changeSetting(userInput, settings);
		}
		// Else, perform a search
		else {
			vector<string> keywords = splitString(userInput);
			vector<SearchResult> results = searchFile(fileName, keywords, settings);
			displaySearchResults(results);
		}

		// Print the menu again and let the user keep choosing.
		printSettings(settings);
		cout << "Your Input > ";
		getline(cin, userInput);
		cout << "\n";
	}

	cout << "Goodbye.\n\n";

	return 0;
}