/*
* CSS343 Project 1: High Rise
* Author: Xavier Hunter
* Date: Janurary 6, 2026
* Description: Remove every Kth element from a circular linked list until only one element remains.
*/

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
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
void printResident(const residentInformation& resident);
void printWinner(const residentInformation& resident);

vector<string> convertToVector();
string printStruct(const residentInformation& resident);
string checkFinalResidentEquivalence(CircularLinkedList<residentInformation>& residents, int K);
int josephus(int n, int k);

bool validateForInt(string input);
int validateUserInput(string input);

int main() {
	// initialize circular and prompt user for names + floors
	CircularLinkedList<residentInformation> residents;
	bool autoGenerate;
	vector<string> names = convertToVector();

	// prompt user to enter testing mode
	string testingInput;
	cout << "Would you like to enter testing mode? (1 for yes, 0 for no): ";
	cin >> testingInput;

	TESTING_MODE = validateUserInput(testingInput);

	// prompt user to auto-generate residents or manually enter
	cout << "Would you like to auto-generate residents? (1 for yes, 0 for no): ";
	cin >> autoGenerate;

	if (!autoGenerate) { // move to auto-generate residents
		generateResidentsM(residents);
	}
	else { // move to manually generate residents
		int numOfResidents;
		cout << "Enter the number of residents to auto-generate: ";
		cin >> numOfResidents;
		generateResidentsA(residents, names, numOfResidents);
	}

	// prompt user for number of elements to be K
	int K;
	cout << "Enter the value of K (every Kth resident will be removed): ";
	cin >> K;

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
	cout << "Enter resident names and their respective floors. Type \"done\" to quit. (name floor)" << endl;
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
			int count = 1; // used when testing to track advances and who should be removed
			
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

// method to print the winner resident message
void printWinner(const residentInformation& resident) {
	cout << "The last remaining resident is " << resident.name << " from floor " << resident.floor << "!" << endl;
}

// helper method to convert possible names text file to vector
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

// helper method to print out struct information
string printStruct(const residentInformation& resident) {
	string residentInfo;
	residentInfo = "Resident Name: " + resident.name + ", Floor: " + to_string(resident.floor) + "\n";
	return residentInfo;
}

// helper method to compare pre-calculated winner vs. played winner (works with josephus method)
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
bool validateForInt(string input) {
	if (input.length() == 0 || input.length() > 1) return false;
	if (input[0] != '0' && input[0] != '1') return false;
	return true;
}

// method to validate user input and reprompt if invalid (works with validateForInt)
int validateUserInput(string input) {
	if (!validateForInt(input)) {

		bool validInput = false;

		do {
			cout << "Invalid input. Please enter 1 for yes or 0 for no: ";
			cin >> input;
			validInput = validateForInt(input);
		} while (!validInput);
	}
	return stoi(input);
}