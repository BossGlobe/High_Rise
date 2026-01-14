/*
* CSS343 Project 1: High Rise
* Author: Xavier Hunter
* Date: Janurary 13, 2026
* Description: Remove every Kth element from a circular linked list until only one element remains.
*/

#include <chrono>
#include <cstdlib>
#include <functional>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "circularlist.h"

using namespace std;

// TESTING

bool TESTING_MODE = false;

// STRUCTS

struct residentInformation {
	string name;
	int floor;
};

// METHODS

void generateResidentsA(CircularLinkedList<residentInformation>& residents, vector<string>& names, int numResidents);
void generateResidentsM(CircularLinkedList<residentInformation>& residents);
void removeResidents(CircularLinkedList<residentInformation>& residents, int K);
void playGame(CircularLinkedList<residentInformation>& residents, int K);
void printResident(const residentInformation& resident);
void printWinner(const residentInformation& resident);

vector<string> convertToVector();
string printStruct(const residentInformation& resident);
string checkFinalResidentEquivalence(CircularLinkedList<residentInformation>& residents, int K);
int josephus(int n, int k);
bool validateForInt(const string& input);
bool validateForPositiveInt(const string& input);
int validateUserInput(string input, function<bool(const string&)> validator, const string& errorMessage);

// EXTRA

vector<residentInformation> inClassTestCase = {
	{"Laing", 1},
	{"Wilder", 2},
	{"Frobisher", 3}
};

int main() {
	// initialization of important beginning variables
	string userInput;
	CircularLinkedList<residentInformation> residents;
	vector<string> names = convertToVector();

	// check if user wants to play in testing mode
	cout << "Would you like to enter testing mode? (1 for yes, 0 for no): ";
	cin >> userInput;

	TESTING_MODE = validateUserInput(userInput, validateForInt, "Invalid Argument. Please enter either 1 or 0: ");
	userInput = ""; // reset user input

	// play initial testing case with Laing, Wilder, and Frobisher
	// check if the user wants to keep playing
	// check if the user wants to stay in testing mode
	if (TESTING_MODE) {
		for (const auto& resident : inClassTestCase) {
			residents.addBack(resident);
		}
		cout << "\nTesting mode enabled. Loaded in-class test case with 3 residents." << endl;

		playGame(residents, 1);

		cout << "\nWould you like to play around in the game some more? (1 for yes, 0 for no): ";
		cin >> userInput;
		if (!validateUserInput(userInput, validateForInt, "Invalid Argument. Please enter either 1 or 0: ")) {
			return 0;
		}

		cout << "\nWould you like to continue in testing mode? (1 for yes, 0 for no): ";
		cin >> userInput;
		TESTING_MODE = validateUserInput(userInput, validateForInt, "Invalid Argument. Please enter either 1 or 0: ");
		userInput = ""; // reset user input
	}

	// check if the user wants to auto-generate a list of names for the game
	bool autoGenerate;
	cout << "\nWould you like to auto-generate residents? (1 for yes, 0 for no): ";
	cin >> userInput;
	autoGenerate = validateUserInput(userInput, validateForInt, "Invalid Argument. Please enter either 1 or 0: ");
	userInput = ""; // reset user input

	if (!autoGenerate) {
		generateResidentsM(residents); // gives resident ability to type in list of names and floors
	}
	else {
		int numOfResidents;
		cout << "\nEnter the number of residents to auto-generate: ";
		cin >> userInput;

		numOfResidents = validateUserInput(userInput, validateForPositiveInt, "Invalid Argument. Please enter a positive integer: ");

		generateResidentsA(residents, names, numOfResidents);
	}

	// prompt user for K value - number of people skipped
	int K;
	cout << "\nEnter the value of K (every Kth resident will be removed): ";
	cin >> userInput;
	K = validateUserInput(userInput, validateForPositiveInt, "Invalid Argument. Please enter a positive integer: ");
	userInput = "";

	// play game
	// print out winner
	playGame(residents, K);
	
	// end program
	return 0;

}

// method to generate residents automatically
// random names picked from names vector
// floors generated randomly between 1 and 100
void generateResidentsA(CircularLinkedList<residentInformation>& residents, vector<string>& names, int numResidents) {
	srand(time(0));
	
	for (int i{ 0 }; i < numResidents; i++) {

		// generate random names from names vector
		string name = names[rand() % names.size()];

		// generate random floor number between 1 and 100
		int floor = (rand() % 100) + 1;

		// create resident information struct
		residentInformation resident;
		resident.name = name;
		resident.floor = floor;

		// add to circular linked list
		residents.addBack(resident);

	}
}

// method to generate residents manually
// user inputs names and floors
void generateResidentsM(CircularLinkedList<residentInformation>& residents) {
	cout << "\nEnter resident names and their respective floors. Type \"done\" to quit. (name floor)" << endl;
	bool flag = true;
	do {
		string line;
		getline(cin, line);

		if (line == "done") {
			flag = false;
		}
		else {
			// parse line into name and floor
			string name;
			int floor;

			size_t spacePos = line.find(' ');
			if (spacePos != string::npos) {
				name = line.substr(0, spacePos);
				floor = stoi(line.substr(spacePos + 1));

				// add name and floor to residents list
				residentInformation resident;
				resident.name = name;
				resident.floor = floor;

				// add to list
				residents.addBack(resident);
			}
		}

	} while (flag);
}

// method to remove every Kth resident from the circular linked list
// every Kth resident (including current front) is removed until only one remains
void removeResidents(CircularLinkedList<residentInformation>& residents, int K) {
	if (residents.empty()) {
		cout << "No residents to remove." << endl;
		return;
	}
	else {
		while (residents.size() > 1) {
			
			// advance K-1 times to reach Kth resident
			for (int i{ 0 }; i < (K - 1); i++) {
				if (TESTING_MODE) {
					cout << "Current resident at front: " << residents.front().name << endl;
				}
				
				residents.advance();

				if (TESTING_MODE) {
					cout << "Current resident after advance: " << residents.front().name << endl;
				}
			}

			// remove Kth resident
			if (TESTING_MODE) {
				cout << "Removing resident: " << residents.front().name << endl;
			}

			residentInformation removedResident = residents.front();
			printResident(removedResident);
			residents.remove();
		}
	}
}

// method to print resident death message
void printResident(const residentInformation& resident) {
	cout << resident.name << " from floor " << resident.floor << " was eaten by their cat!" << endl;
}

// method to play the game until one resident remains
void playGame(CircularLinkedList<residentInformation>& residents, int K) {
	// call Josephus function to verify final resident
	string finalResidentCheck = checkFinalResidentEquivalence(residents, K);

	// remove players until one remains
	removeResidents(residents, K);

	// announce the winner
	residentInformation winner = residentInformation();
	winner = residents.front();
	printWinner(winner);

	if (TESTING_MODE) {
		// verify final resident vs. pre-calculated winner
		if (finalResidentCheck == winner.name) {
			cout << "Final resident matches pre-calculated winner: " << finalResidentCheck << endl;
		}
		else {
			cout << "Final resident does NOT match pre-calculated winner! Pre-calculated: " << finalResidentCheck << ", Game winner: " << winner.name << endl;
		}
	}
	
	// clear any remaining variables, lists, etc.
	residents.clear();
}

// method to print the winner resident message
void printWinner(const residentInformation& resident) {
	cout << "The last remaining resident is " << resident.name << " from floor " << resident.floor << "!" << endl;
}

// method to convert possible names text file to vector
vector<string> convertToVector() {
	vector<string> names;

	string myName;
	ifstream namesFile("first-names.txt");

	while (getline(namesFile, myName)) {
		names.push_back(myName);
	}

	namesFile.close();

	return names;
}

// method to print out struct information
string printStruct(const residentInformation& resident) {
	string residentInfo;
	residentInfo = "Resident Name: " + resident.name + ", Floor: " + to_string(resident.floor) + "\n";
	return residentInfo;
}

// method to compare pre-calculated winner vs. played winner (works with josephus method)
string checkFinalResidentEquivalence(CircularLinkedList<residentInformation>& residents, int K) {
	vector<string> listOfPlayers;
	
	for (int i{ 0 }; i < residents.size(); i++) {
		listOfPlayers.push_back(residents.at(i).name);
	}
	
	// josephus problem
	int winnerIndex = josephus(listOfPlayers.size(), K);
	return listOfPlayers[winnerIndex];
}

// method to pre-calculate the winner's index using the Josephus problem solution
// will only run when testing mode is enabled
int josephus(int n, int k) {
	if (n == 1)
		return 0;
	else
		return (josephus(n - 1, k) + k) % n;
}

// method to validate user input for integer (1 or 0)
bool validateForInt(const string& input) {
	if (input.length() == 0 || input.length() > 1) return false;
	if (input[0] != '0' && input[0] != '1') return false;
	return true;
}

// method to validate user input for positive integer
bool validateForPositiveInt(const string& input) {
	if (input.length() == 0) return false;
	for (char c : input) {
		if (!isdigit(c)) return false;
	}
	return true;
}

// method to validate user input and reprompt if invalid
// made generic to accept the different validator functions
int validateUserInput(string input, function<bool(const string&)> validator, const string& errorMessage) {
	while (!validator(input)) {
		cout << "\nTest Failed!" << endl;
		cout << errorMessage;
		cin >> input;
	}
	return stoi(input);
}
