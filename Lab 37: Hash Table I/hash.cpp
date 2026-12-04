#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int sum_ascii(const string& str);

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
    string code;
    int total = 0;
    while (infile >> code) {
        int result = sum_ascii(code);
        cout << "Code: " << code << ", Sum of ASCII values: " << result << endl;
        total += result;
    }
    cout << "Total sum of ASCII values: " << total << endl;
    return 0;
}

int sum_ascii(const string& str) {
    int sum = 0;
    for (char c: str) {
        sum += (int) c;
    }
    return sum;
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
