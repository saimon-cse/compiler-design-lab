#include <bits/stdc++.h>
using namespace std;

bool isKeyword(const string &s) {
    static const unordered_set<string> keywords = {
        "auto","break","case","char","const","continue","default","do","double",
        "else","enum","extern","float","for","goto","if","int","long","register",
        "return","short","signed","sizeof","static","struct","switch","typedef",
        "union","unsigned","void","volatile","while","bool","namespace","using",
        "class","public","private","protected","template","typename",
        "new","delete","try","catch","throw"
    };
    return keywords.count(s);
}

bool isValidVariable(const string &name) {

    if (name.empty()) return false;

    // First character check
    if (!(isalpha(name[0]) || name[0] == '_'))
        return false;

    // Remaining characters
    for (int i = 1; i < name.size(); i++) {
        if (!(isalnum(name[i]) || name[i] == '_'))
            return false;
    }

    // Keyword check
    if (isKeyword(name))
        return false;

    return true;
}

int main() {
    string s;
    cin >> s;

    if (isValidVariable(s))
        cout << "Valid variable name\n";
    else
        cout << "Invalid variable name\n";
}
