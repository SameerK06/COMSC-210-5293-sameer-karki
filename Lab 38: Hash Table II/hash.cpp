#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <list>
#include <algorithm>

using namespace std;

int gen_hash_index(const string& str);
void print_first_100(const map<int, list<string>>& hash_table);
void search_code(const map<int, list<string>>& hash_table, const string& code);
void add_code(map<int, list<string>>& hash_table, const string& code);
bool remove_code(map<int, list<string>>& hash_table, const string& code);
void modify_code(map<int, list<string>>& hash_table, const string& old_code, const string& new_code);

int main() {
    // Started Prof provided code
    // char a = 'A';
    // cout << a << endl;
    // cout << (int) a << endl;
    // int b = 66;
    // cout << b << endl;
    // cout << (char) b << endl;

    // Student test string
    // string test = "ABC";
    // int result = sum_ascii(test);
    // cout << "String: " << test << endl;
    // cout << "Sum of ASCII values: " << result << endl;
    // return 0;

    // File Testing
    ifstream infile("lab-37-data-3.txt");
    if (!infile) {
        cout << "Error: Could not open data file." << endl;
        return 1;
    }

    map<int, list<string>> hash_table;
    string code;
    int total = 0;
    while (infile >> code) {
        int hash_index = gen_hash_index(code);
        hash_table[hash_index].push_back(code);
    }
    infile.close();

    int choice = 0;
    while (choice != 6) {
        cout << "\nMenu" << endl;
        cout << "1. Print first 100 entries" << endl;
        cout << "2. Search for a code" << endl;
        cout << "3. Add a code" << endl;
        cout << "4. Remove a code" << endl;
        cout << "5. Modify a code" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: {
                print_first_100(hash_table);
                break;
            }
            case 2: {
                string target;
                cout << "Enter code to search: ";
                cin >> target;
                search_code(hash_table, target);
                break;
            }
            case 3: {
                string new_code;
                cout << "Enter code to add: ";
                cin >> new_code;
                add_code(hash_table, new_code);
                break;
            }
            case 4: {
                string remove_target_code;
                cout << "Enter code to remove: ";
                cin >> remove_target_code;
                if (remove_code(hash_table, remove_target_code)) {
                    cout << "Code " << remove_target_code << " removed successfully." << endl;
                } else {
                    cout << "Code " << remove_target_code << " not found." << endl;
                }
                break;
            }
            case 5: {
                string old_code, new_code;
                cout << "Enter code to modify: ";
                cin >> old_code;
                cout << "Enter new code: ";
                cin >> new_code;
                modify_code(hash_table, old_code, new_code);
                break;
            }
            case 6: {
                cout << "Exiting program" << endl;
                break;
            }
            default: {
                cout << "Invalid choice. Please try again." << endl;
                break;
            } 
        }
    }
    return 0;
}

int gen_hash_index(const string& str) {
    int sum = 0;
    for (char c: str) {
        sum += (int) c;
    }
    return sum;
}

void print_first_100(const map<int, list<string>>& hash_table) {
    int count = 0;
    for (const auto& entry : hash_table) {
        if (count >= 100) {
            break;
        }
        cout << "Hash Index: " << entry.first << ": ";
        for (const string& code : entry.second) {
            cout << code << " ";
        }
        cout << endl;
        count++;
    }
}

void search_code(const map<int, list<string>>& hash_table, const string& code) {
    int index = gen_hash_index(code);
    auto it = hash_table.find(index);
    if (it != hash_table.end()) {
        const list<string>& codes = it->second;
        auto list_it = find(codes.begin(), codes.end(), code);
        if (list_it != codes.end()) {
            cout << "Code " << code << " found at hash index " << index << endl;
        } else {
            cout << "Code " << code << " not found at hash index " << index << endl;
        }
    } else {
        cout << "Code " << code << " not found in the hash table" << endl;
    }
}

void add_code(map<int, list<string>>& hash_table, const string& code) {
    int index = gen_hash_index(code);
    hash_table[index].push_back(code);
    cout << "Code " << code << " added at hash index " << index << endl;
}

bool remove_code(map<int, list<string>>& hash_table, const string& code) {
    int index = gen_hash_index(code);
    auto it = hash_table.find(index);
    if (it != hash_table.end()) {
        list<string>& codes = it->second;
        auto list_it = find(codes.begin(), codes.end(), code);
        if (list_it != codes.end()) {
            codes.erase(list_it);
            if (codes.empty()) {
                hash_table.erase(it);
            }
            return true;
        }
    }
    return false;
}

void modify_code(map<int, list<string>>& hash_table, const string& old_code, const string& new_code) {
    if (remove_code(hash_table, old_code)) {
        add_code(hash_table, new_code);
        cout << "Code " << old_code << " modified to " << new_code << endl;
    } else {
        cout << "Code " << old_code << " not found. Modification failed" << endl;
    }
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
