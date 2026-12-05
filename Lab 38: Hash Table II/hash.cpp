#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <list>

using namespace std;

int gen_hash_index(const string& str);
void print_first_100(const map<int, list<string>>& hash_table);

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
        cout << "Menu" << endl;
        cout << "1. Print first 100 hash table entries" << endl;
        cout << 
    }

//     int count = 0;
//     for (const auto& entry : hash_table) {
//         if (count >= 100) {
//             break;
//         }
//         cout << "Hash Index: " << entry.first << ": ";
//         for (const string& code : entry.second) {
//             cout << code << " ";
//         }
//         cout << endl;
//         count++;
//     }
// }

// int gen_hash_index(const string& str) {
//     int sum = 0;
//     for (char c: str) {
//         sum += (int) c;
//     }
//     return sum;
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

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
