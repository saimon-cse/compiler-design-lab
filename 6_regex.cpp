#include <bits/stdc++.h>
using namespace std;

int main() {
    string pattern, input;

    cout << "Enter the regex pattern: ";
    getline(cin, pattern);

    cout << "Enter the string to validate: ";
    getline(cin, input);

    regex re(pattern);

    if (regex_match(input, re)) {
        cout << "Valid string according to the regex.\n";
    } else {
        cout << "Invalid string according to the regex.\n";
    }
}
