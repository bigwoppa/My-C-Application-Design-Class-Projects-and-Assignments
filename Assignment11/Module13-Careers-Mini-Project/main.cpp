// Module 13 Mini-Project: Record Manager
//
// Mini-project checklist and where each item lives in this file:
//
// [1] Menu                  -> roleMenu(), adminMenu(), regularUserMenu()
// [2] Functions             -> trim(), toLower(), readInteger(), readName(), readLine()
// [3] Data storage          -> RecordManager::loadFromFile() / saveToFile() (records.csv)
// [4] Input validation      -> readInteger(), readName(), RecordManager::isValidName()
// [5] Search                -> binary search by ID, partial name search
// [6] User roles            -> User (base), Admin, RegularUser
// [7] Original feature      -> SearchAssistant: plain-English requests ("find Morgan")
// [8] GitHub repository     -> this folder in my class repo
//
// Build: g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o record_manager

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

const string DATA_FILE = "records.csv";
const size_t MAX_NAME_LENGTH = 80;
const size_t MAX_REQUEST_LENGTH = 200;

// ---------------------------------------------------------------------------
// Helper functions
// ---------------------------------------------------------------------------

string trim(const string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

string toLower(string text) {
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return text;
}

// ---------------------------------------------------------------------------
// Data
// ---------------------------------------------------------------------------

struct Record {
    int id;
    string name;
};

void printRecord(const Record& record) {
    cout << "ID: " << record.id << " | Name: " << record.name << '\n';
}

class RecordManager {
private:
    vector<Record> records;   // always kept sorted by ID
    string fileName;

    // Inserts without saving. Used by addRecord() and while loading the file.
    bool insertSorted(int id, const string& name) {
        if (id <= 0 || !isValidName(name) || binarySearch(id) != -1) {
            return false;
        }
        auto position = records.begin();
        while (position != records.end() && position->id < id) {
            ++position;
        }
        records.insert(position, {id, name});
        return true;
    }

public:
    explicit RecordManager(string file) : fileName(std::move(file)) {}

    // Names are stored in a CSV file, so commas are not allowed in a name.
    static bool isValidName(const string& name) {
        return !trim(name).empty() && name.size() <= MAX_NAME_LENGTH &&
               name.find(',') == string::npos;
    }

    // Returns the record's index, or -1 when the ID is not found.
    int binarySearch(int targetId) const {
        int left = 0;
        int right = static_cast<int>(records.size()) - 1;
        while (left <= right) {
            int middle = left + (right - left) / 2;
            if (records[middle].id == targetId) return middle;
            if (records[middle].id < targetId) {
                left = middle + 1;
            } else {
                right = middle - 1;
            }
        }
        return -1;
    }

    // Loads records from the CSV file. Bad lines are skipped and counted so
    // one damaged line does not stop the program. Returns false if the file
    // does not exist yet.
    bool loadFromFile() {
        ifstream input(fileName);
        if (!input) return false;

        records.clear();
        string line;
        int lineNumber = 0;
        int skipped = 0;
        while (getline(input, line)) {
            ++lineNumber;
            line = trim(line);
            if (line.empty() || (lineNumber == 1 && line == "id,name")) continue;

            const auto comma = line.find(',');
            if (comma == string::npos) { ++skipped; continue; }

            istringstream idText(line.substr(0, comma));
            int id;
            char extra;
            string name = trim(line.substr(comma + 1));
            if (!(idText >> id) || (idText >> extra) || !insertSorted(id, name)) {
                ++skipped;
            }
        }
        cout << "Loaded " << records.size() << " record(s) from " << fileName << ".\n";
        if (skipped > 0) {
            cout << "Warning: skipped " << skipped << " invalid line(s) in " << fileName << ".\n";
        }
        return true;
    }

    // Writes every record to the CSV file. Called after each change so data
    // is not lost if the program closes.
    bool saveToFile() const {
        ofstream output(fileName);
        if (!output) return false;
        output << "id,name\n";
        for (const Record& record : records) {
            output << record.id << ',' << record.name << '\n';
        }
        return static_cast<bool>(output);
    }

    bool addRecord(int id, const string& name) {
        return insertSorted(id, trim(name));
    }

    bool deleteRecord(int id) {
        int index = binarySearch(id);
        if (index == -1) return false;
        records.erase(records.begin() + index);
        return true;
    }

    bool renameRecord(int id, const string& newName) {
        int index = binarySearch(id);
        if (index == -1 || !isValidName(newName)) return false;
        records[index].name = trim(newName);
        return true;
    }

    bool exists(int id) const { return binarySearch(id) != -1; }

    const vector<Record>& getRecords() const { return records; }

    void viewRecords() const {
        if (records.empty()) {
            cout << "No records are available.\n";
            return;
        }
        cout << "\nRecords (sorted by ID)\n";
        cout << "----------------------\n";
        for (const Record& record : records) printRecord(record);
        cout << "Total: " << records.size() << " record(s)\n";
    }

    void findById(int id) const {
        int index = binarySearch(id);
        if (index == -1) {
            cout << "Record not found.\n";
        } else {
            cout << "Found record - ";
            printRecord(records[index]);
        }
    }

    // Case-insensitive partial match, so "mor" finds "Morgan Diaz".
    vector<Record> findByName(const string& text) const {
        vector<Record> matches;
        const string target = toLower(trim(text));
        if (target.empty()) return matches;
        for (const Record& record : records) {
            if (toLower(record.name).find(target) != string::npos) {
                matches.push_back(record);
            }
        }
        return matches;
    }
};

// ---------------------------------------------------------------------------
// [7] Original feature: search assistant
// ---------------------------------------------------------------------------
// This is the feature I designed in Module 9, now connected to the real
// RecordManager. It turns a plain-English request like "find Morgan" or
// "show record 102" into search terms. It is an offline mock: simple keyword
// matching stands in for an AI model. It is read-only, and every result it
// shows is a real record from RecordManager.

class SearchAssistant {
private:
    static bool isFillerWord(const string& word) {
        static const vector<string> filler = {
            "find", "show", "search", "look", "up", "get", "me", "the",
            "record", "records", "for", "please", "id", "named", "called", "with"
        };
        return find(filler.begin(), filler.end(), word) != filler.end();
    }

public:
    vector<Record> search(const string& request, const RecordManager& manager) const {
        istringstream input(toLower(request));
        vector<string> terms;
        string word;
        while (input >> word) {
            if (!isFillerWord(word)) terms.push_back(word);
        }

        vector<Record> matches;
        if (terms.empty()) return matches;

        // Every term must match either part of the name or the exact ID.
        for (const Record& record : manager.getRecords()) {
            const string name = toLower(record.name);
            bool allTermsMatch = true;
            for (const string& term : terms) {
                if (name.find(term) == string::npos && term != to_string(record.id)) {
                    allTermsMatch = false;
                    break;
                }
            }
            if (allTermsMatch) matches.push_back(record);
        }
        return matches;
    }
};

// ---------------------------------------------------------------------------
// [6] User roles
// ---------------------------------------------------------------------------

class User {
protected:
    string username;
    RecordManager& manager;

public:
    User(string name, RecordManager& recordManager)
        : username(std::move(name)), manager(recordManager) {}
    virtual ~User() = default;

    void viewRecords() const { manager.viewRecords(); }
    void searchById(int id) const { manager.findById(id); }

    void searchByName(const string& text) const {
        vector<Record> matches = manager.findByName(text);
        if (matches.empty()) {
            cout << "No records match \"" << text << "\".\n";
            return;
        }
        cout << matches.size() << " match(es):\n";
        for (const Record& record : matches) printRecord(record);
    }

    void askAssistant(const string& request) const {
        SearchAssistant assistant;
        vector<Record> matches = assistant.search(request, manager);
        if (matches.empty()) {
            cout << "[Assistant] No matching records. Try a name or an ID, like \"find Morgan\".\n";
            return;
        }
        cout << "[Assistant] Matching records:\n";
        for (const Record& record : matches) printRecord(record);
    }

    virtual void showPermissions() const = 0;
};

class Admin : public User {
private:
    void saveOrWarn() {
        if (!manager.saveToFile()) {
            cout << "Warning: could not save to " << DATA_FILE
                 << ". Changes will be lost when you exit.\n";
        }
    }

public:
    Admin(string name, RecordManager& recordManager)
        : User(std::move(name), recordManager) {}

    void addRecord(int id, const string& name) {
        if (manager.exists(id)) {
            cout << "A record with ID " << id << " already exists. Nothing was changed.\n";
        } else if (manager.addRecord(id, name)) {
            cout << "Record added and saved.\n";
            saveOrWarn();
        } else {
            cout << "Record could not be added.\n";
        }
    }

    void renameRecord(int id, const string& newName) {
        if (manager.renameRecord(id, newName)) {
            cout << "Record updated and saved.\n";
            saveOrWarn();
        } else {
            cout << "Record not found.\n";
        }
    }

    void deleteRecord(int id) {
        if (manager.deleteRecord(id)) {
            cout << "Record deleted and saved.\n";
            saveOrWarn();
        } else {
            cout << "Record not found.\n";
        }
    }

    bool hasRecord(int id) const { return manager.exists(id); }

    void showPermissions() const override {
        cout << username << " is an Admin and can add, edit, delete, view, and search records.\n";
    }
};

class RegularUser : public User {
public:
    RegularUser(string name, RecordManager& recordManager)
        : User(std::move(name), recordManager) {}

    void showPermissions() const override {
        cout << username << " is a Regular User and can only view and search records.\n";
    }
};

// ---------------------------------------------------------------------------
// [4] Input validation
// ---------------------------------------------------------------------------

// Reads the whole line so inputs such as 12abc and 1.5 are rejected.
int readInteger(const string& prompt, int minimum, int maximum) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) throw runtime_error("Input closed.");
        istringstream input(line);
        int value;
        char extra;
        if ((input >> value) && !(input >> extra) && value >= minimum && value <= maximum) {
            return value;
        }
        cout << "Enter a whole number from " << minimum << " to " << maximum
             << ". Please try again.\n";
    }
}

int readId(const string& prompt) {
    return readInteger(prompt, 1, numeric_limits<int>::max());
}

string readName(const string& prompt) {
    while (true) {
        cout << prompt;
        string name;
        if (!getline(cin, name)) throw runtime_error("Input closed.");
        name = trim(name);
        if (RecordManager::isValidName(name)) return name;
        cout << "Name must be 1-" << MAX_NAME_LENGTH
             << " characters and cannot contain a comma. Try again.\n";
    }
}

// For search text: cannot be blank and has a length limit.
string readLine(const string& prompt, size_t maxLength) {
    while (true) {
        cout << prompt;
        string text;
        if (!getline(cin, text)) throw runtime_error("Input closed.");
        text = trim(text);
        if (!text.empty() && text.size() <= maxLength) return text;
        cout << "Enter 1-" << maxLength << " characters. Try again.\n";
    }
}

bool confirm(const string& prompt) {
    while (true) {
        string answer = toLower(readLine(prompt + " (y/n): ", 3));
        if (answer == "y" || answer == "yes") return true;
        if (answer == "n" || answer == "no") return false;
        cout << "Please type y or n.\n";
    }
}

// ---------------------------------------------------------------------------
// [1] Menus
// ---------------------------------------------------------------------------

void adminMenu(Admin& admin) {
    int choice;
    do {
        cout << "\nAdmin Menu\n"
             << "1. View records\n"
             << "2. Search by ID\n"
             << "3. Search by name\n"
             << "4. Ask the search assistant\n"
             << "5. Add record\n"
             << "6. Edit record name\n"
             << "7. Delete record\n"
             << "0. Log out\n";
        choice = readInteger("Choice: ", 0, 7);

        switch (choice) {
            case 1: admin.viewRecords(); break;
            case 2: admin.searchById(readId("ID to find: ")); break;
            case 3: admin.searchByName(readLine("Name or part of a name: ", MAX_NAME_LENGTH)); break;
            case 4: admin.askAssistant(readLine("Ask (e.g. find Morgan): ", MAX_REQUEST_LENGTH)); break;
            case 5: {
                int id = readId("New record ID: ");
                if (admin.hasRecord(id)) {
                    cout << "A record with ID " << id << " already exists. Nothing was changed.\n";
                    break;
                }
                admin.addRecord(id, readName("Record name (1-80 characters): "));
                break;
            }
            case 6: {
                int id = readId("ID to edit: ");
                if (!admin.hasRecord(id)) {
                    cout << "Record not found.\n";
                    break;
                }
                admin.renameRecord(id, readName("New name (1-80 characters): "));
                break;
            }
            case 7: {
                int id = readId("ID to delete: ");
                if (!admin.hasRecord(id)) {
                    cout << "Record not found.\n";
                    break;
                }
                admin.searchById(id);
                if (confirm("Delete this record?")) {
                    admin.deleteRecord(id);
                } else {
                    cout << "Delete cancelled.\n";
                }
                break;
            }
            default: break;
        }
    } while (choice != 0);
}

void regularUserMenu(RegularUser& user) {
    int choice;
    do {
        cout << "\nRegular User Menu\n"
             << "1. View records\n"
             << "2. Search by ID\n"
             << "3. Search by name\n"
             << "4. Ask the search assistant\n"
             << "0. Log out\n";
        choice = readInteger("Choice: ", 0, 4);

        switch (choice) {
            case 1: user.viewRecords(); break;
            case 2: user.searchById(readId("ID to find: ")); break;
            case 3: user.searchByName(readLine("Name or part of a name: ", MAX_NAME_LENGTH)); break;
            case 4: user.askAssistant(readLine("Ask (e.g. find Morgan): ", MAX_REQUEST_LENGTH)); break;
            default: break;
        }
    } while (choice != 0);
}

int main() {
    try {
        RecordManager manager(DATA_FILE);

        // [3] Load saved records. On the first run there is no file yet, so
        // start with sample records and create the file.
        if (!manager.loadFromFile()) {
            cout << "No " << DATA_FILE << " found. Creating it with sample records.\n";
            manager.addRecord(103, "Jordan Lee");
            manager.addRecord(101, "Avery Smith");
            manager.addRecord(102, "Morgan Diaz");
            if (!manager.saveToFile()) {
                cout << "Warning: could not create " << DATA_FILE << ".\n";
            }
        }

        Admin admin("Alex", manager);
        RegularUser regularUser("Taylor", manager);

        int roleChoice;
        do {
            cout << "\nRecord Management System\n"
                 << "1. Log in as Admin\n"
                 << "2. Log in as Regular User\n"
                 << "0. Exit\n";
            roleChoice = readInteger("Choice: ", 0, 2);

            if (roleChoice == 1) {
                admin.showPermissions();
                adminMenu(admin);
            } else if (roleChoice == 2) {
                regularUser.showPermissions();
                regularUserMenu(regularUser);
            }
        } while (roleChoice != 0);

        cout << "Goodbye!\n";
    } catch (const runtime_error& error) {
        cout << '\n' << error.what() << " Exiting safely.\n";
    }
    return 0;
}
