#include <bits/stdc++.h>
using namespace std;

int main() {
    ifstream file("test.c"); // input C file
    if (!file.is_open()) {
        cerr << "Cannot open file\n";
        return 1;
    }

    string line;
    bool inBlockComment = false;

    while (getline(file, line)) {
        string commentLine = "";
        size_t i = 0;
        while (i < line.size()) {
            if (!inBlockComment && i + 1 < line.size() && line[i] == '/' && line[i+1] == '/') {
                // Single-line comment
                commentLine = line.substr(i); // from '//' to end
                break; // rest of line is comment
            } 
            else if (!inBlockComment && i + 1 < line.size() && line[i] == '/' && line[i+1] == '*') {
                // Start of block comment
                inBlockComment = true;
                i += 2; // skip /*
                commentLine += "/*";
            } 
            else if (inBlockComment && i + 1 < line.size() && line[i] == '*' && line[i+1] == '/') {
                // End of block comment
                inBlockComment = false;
                commentLine += "*/";
                i += 2; 
                continue; // continue scanning rest of line
            } 
            else if (inBlockComment) {
                commentLine += line[i];
            }
            i++;
        }

        if (!commentLine.empty())
            cout << commentLine << endl;
    }

    file.close();
}
