#include <bits/stdc++.h>
using namespace std;

bool isValidVariable(const string &name) {
    if (name.empty()) return false;
    if (!(isalpha(name[0]) || name[0] == '_')) return false;

    for (int i = 1; i < name.size(); i++) {
        if (!(isalnum(name[i]) || name[i] == '_'))
            return false;
    }
    return true;
}

bool isType(const string &s) {
    static vector<string> types = {
        "int","float","double","char","long","short",
        "unsigned","signed","bool"
    };
    return find(types.begin(), types.end(), s) != types.end();
}

vector<string> extractVariables(string line) {
    vector<string> vars;

    stringstream ss(line);
    string type;
    ss >> type;

    if (!isType(type)) return vars;  // not a declaration

    string rest;
    getline(ss, rest);

    // remove symbols except underscore
    for (char &c : rest) {
        if (c == '=' || c == ';' || c == ',')
            c = ' ';   // replace with space
    }

    stringstream ss2(rest);
    string token;
    while (ss2 >> token) {
        // if token starts with digit, it's a value, skip it
        if (!isdigit(token[0])) vars.push_back(token);
    }

    return vars;
}

int main() {
    ifstream file("test.c"); // your C file
    string line;

    while (getline(file, line)) {
        vector<string> vars = extractVariables(line);

        for (auto &v : vars) {
            cout << v << " -> ";
            if (isValidVariable(v))
                cout << "VALID\n";
            else
                cout << "INVALID\n";
        }
    }
}
