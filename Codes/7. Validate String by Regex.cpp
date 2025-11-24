#include <iostream>
#include <regex>
using namespace std;

int main() {
    string str;
    cout << "Enter string: ";
    cin >> str;
    regex pattern("^[a-zA-Z_][a-zA-Z0-9_]*$"); // variable regex
    cout << (regex_match(str, pattern) ? "Valid" : "Invalid") << endl;
}
