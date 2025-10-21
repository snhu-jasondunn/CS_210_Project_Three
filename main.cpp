/*
*   File: main.ccp
*   Date: 10/19/2025
*   Author: Jason Dunn
*   Project: Project Three Assignment
*   Description:
*    - Reads items from CS210_Project_Three_Input_File.txt
*    - Counts purchase frequencies using map<string, int>
*    - Immediately writes a backup file frequency.dat (item count per line)
*    - Provides an interactive menu:
*        1) Query frequency for a specific item
*        2) Print all items with numeric frequencies
*        3) Print a text-based histogram using asterisks
*        4) Exit
*/

#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

class GroceryTracker {
public:
    // Load items from a file and build the in-memory frequency table.
    // Returns true if successful, false otherwise.
    bool LoadDataFromFile(const string& inputFilePath) {
        ifstream inFile(inputFilePath);
        if (!inFile.is_open()) {
            cerr << "Error: Could not open input file: " << inputFilePath << "\n";
            return false;
        }

        // Reset any prior state
        itemFrequencies_.clear();

        // Read tokens separated by whitespace (each token is considered an "item" name)
        string item;
        while (inFile >> item) {
            ++itemFrequencies_[item];
        }

        inFile.close();
        return true;
    }

    // Write out the current frequency table to a backup file (frequency.dat) as "Item count" per line.
    bool WriteBackupFile(const string& backupFilePath) const {
        ofstream outFile(backupFilePath, ios::trunc);
        if (!outFile.is_open()) {
            cerr << "Error: Could not create backup file: " << backupFilePath << "\n";
            return false;
        }

        for (const auto& pair : itemFrequencies_) {
            outFile << pair.first << " " << pair.second << "\n";
        }

        outFile.close();
        return true;
    }

    // Return the frequency for a single item. If the item does not exist, returns 0.
    int GetItemFrequency(const string& item) const {
        auto it = itemFrequencies_.find(item);
        if (it != itemFrequencies_.end()) {
            return it->second;
        }
        return 0;
    }

    // Print every item and its numeric frequency.
    void PrintAllFrequencies() const {
        if (itemFrequencies_.empty()) {
            cout << "(No items loaded.)\n";
            return;
        }

        // Find the longest item string for nicer alignment
        size_t width = 0;
        for (const auto& pair : itemFrequencies_) {
            if (pair.first.size() > width) {
                width = pair.first.size();
            }
        }

        for (const auto& pair : itemFrequencies_) {
            cout << left << setw(static_cast<int>(width) + 2)
                << pair.first
                << pair.second << "\n";
        }
    }

    // Print a text-based histogram using asterisks.
    void PrintHistogram(char barChar = '*') const {
        if (itemFrequencies_.empty()) {
            cout << "(No items loaded.)\n";
            return;
        }

        size_t width = 0;
        for (const auto& pair : itemFrequencies_) {
            if (pair.first.size() > width) {
                width = pair.first.size();
            }
        }

        for (const auto& pair : itemFrequencies_) {
            cout << left << setw(static_cast<int>(width) + 2)
                << pair.first;

            for (int i = 0; i < pair.second; ++i) {
                cout << barChar;
            }
            cout << "\n";
        }
    }

private:
    // Private data structure to hold item -> frequency
    map<string, int> itemFrequencies_;
};

// Utility: Get a safe integer choice from the user (1-4).
int GetMenuChoice() {
    int choice;
    while (true) {
        cout << "\nMenu\n"
            << "1. Search for an item\n"
            << "2. Print all item frequencies\n"
            << "3. Print histogram\n"
            << "4. Exit\n"
            << "Enter your choice (1-4): ";

        if (cin >> choice && choice >= 1 && choice <= 4) {
            // consume trailing newline
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }

        // Bad input: clear flags and discard wrong input
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid selection. Please enter a number from 1 to 4.\n";
    }
}

// Entry point
int main() {
    const string INPUT_FILE = "CS210_Project_Three_Input_File.txt";
    const string BACKUP_FILE = "frequency.dat";

    GroceryTracker tracker;

    // Load data at startup
    if (!tracker.LoadDataFromFile(INPUT_FILE)) {
        cout << "The program cannot continue without the input file.\n" << "Please ensure \"" << INPUT_FILE << "\" is in the working directory.\n";
        return 1; // exit with error code
    }

    // Create backup file immediately at startup
    if (tracker.WriteBackupFile(BACKUP_FILE)) {
        cout << "Backup created: " << BACKUP_FILE << "\n";
    }
    else {
        cout << "Warning: Backup file could not be created.\n";
    }

    // Main loop
    bool running = true;
    while (running) {
        int choice = GetMenuChoice();

        switch (choice) {
        case 1: {
            cout << "Enter the item to search for: ";
            string query;
            getline(cin, query); // allow items with spaces if present

            int count = tracker.GetItemFrequency(query);
            cout << query << " " << count << "\n";
            break;
        }
        case 2: {
            tracker.PrintAllFrequencies();
            break;
        }
        case 3: {
            tracker.PrintHistogram('*');
            break;
        }
        case 4: {
            cout << "Exiting program. Goodbye!\n";
            running = false;
            break;
        }
        default:
            // Should never hit this because GetMenuChoice restricts inputs.
            break;
        }
    }

    return 0;
}
