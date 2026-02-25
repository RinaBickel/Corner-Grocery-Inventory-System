#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <limits>

using namespace std;

// Class to handle grocery tracking
class GroceryTracker {

private:
	map<string, int> frequencyMap;

public:

	// Load items from input file and count fequencies
	void LoadItemsFromFile(const string& inputFileName) {
		ifstream inFile(inputFileName);
		string item;

		if (!inFile.is_open()) {
			cout << "Error opening input file." << endl;
			return;
		}

		// Reach each item and count frequency
		while (inFile >> item) {
			frequencyMap[item]++;
		}

		inFile.close();
	}

	// Return frequency of specific item
	int GetItemFrequency(const string& itemName) const {
		if (frequencyMap.count(itemName)) {
			return frequencyMap.at(itemName);
		}
		return 0;
	}

	// Print all items and their frequencies
	void PrintAllFrequencies() const {
		for (const auto& pair : frequencyMap) {
			cout << pair.first << " " << pair.second << endl;
		}
	}

	// Print histogram using asterisks
	void PrintHistogram() const {
		for (const auto& pair : frequencyMap) {
			cout << pair.first << " ";
			for (int i = 0; i < pair.second; ++i) {
				cout << "*";
			}
			cout << endl;
		}
	}

	// Create frequency.dat backup file
	void WriteFrequencyFile(const string& outputFileName) const {
		ofstream outFile(outputFileName);

		if (!outFile.is_open()) {
			cout << "Error creating output file." << endl;
			return;
		}

		outFile.close();
	}
};

int main() {

	GroceryTracker tracker;

	// Load file
	tracker.LoadItemsFromFile("CS210_Project_Three_Input_File.txt");

	// Automatically create backup file
	tracker.WriteFrequencyFile("frequency.dat");

	int choice = 0;

	while (choice != 4) {
		cout << "\nCorner Grocer Menu\n";
		cout << "1. Look up item frequency\n";
		cout << "2. Print all item frequencies\n";
		cout << "3. Print historgram\n";
		cout << "4. Exit\n";
		cout << "Enter your choice: ";

		cin >> choice;

		// Input validation
		if (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid input. Please enter a number 1-4.\n";
			continue;
		}

		if (choice == 1) {
			string itemName;
			cout << "Enter item name: ";
			cin >> itemName;
			cout << itemName << " frequency: "
				<< tracker.GetItemFrequency(itemName) << endl;
		}
		else if (choice == 2) {
			tracker.PrintAllFrequencies();
		}
		else if (choice == 3) {
			tracker.PrintHistogram();
		}
		else if (choice == 4) {
			cout << "Exiting program. Goodbye!\n";
		}
		else {
			cout << "Invalid choice. Please select 1-4.\n";
		}
	}

	return 0;
}