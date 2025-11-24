#include <bits/stdc++.h>
using namespace std;

bool isOpening(char c) {
    return c == '(' || c == '{' || c == '[';
}

bool isClosing(char c) {
    return c == ')' || c == '}' || c == ']';
}

bool matches(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

int main() {
    ifstream file("test.c");
    if (!file.is_open()) {
        cerr << "Cannot open file\n";
        return 1;
    }

    stack<char> s;
    bool inString = false;
    bool inChar = false;
    bool inLineComment = false;
    bool inBlockComment = false;

    string line;
    while (getline(file, line)) {
        for (size_t i = 0; i < line.size(); i++) {
            char c = line[i];

            // Handle string literals
            if (!inChar && !inLineComment && !inBlockComment && c == '"' && (i == 0 || line[i-1] != '\\')) {
                inString = !inString;
                continue;
            }

            // Handle char literals
            if (!inString && !inLineComment && !inBlockComment && c == '\'' && (i == 0 || line[i-1] != '\\')) {
                inChar = !inChar;
                continue;
            }

            // Handle comments
            if (!inString && !inChar) {
                if (!inBlockComment && !inLineComment && i+1 < line.size() && line[i] == '/' && line[i+1] == '/') {
                    inLineComment = true;
                    break; // rest of line is comment
                }
                if (!inBlockComment && !inLineComment && i+1 < line.size() && line[i] == '/' && line[i+1] == '*') {
                    inBlockComment = true;
                    i++; // skip *
                    continue;
                }
                if (inBlockComment && i+1 < line.size() && line[i] == '*' && line[i+1] == '/') {
                    inBlockComment = false;
                    i++; // skip /
                    continue;
                }
            }

            // If inside string, char, or comment, ignore parentheses
            if (inString || inChar || inLineComment || inBlockComment) continue;

            // Validate parentheses
            if (isOpening(c)) {
                s.push(c);
            } else if (isClosing(c)) {
                if (s.empty() || !matches(s.top(), c)) {
                    cout << "Invalid parentheses\n";
                    return 0;
                }
                s.pop();
            }
        }
        inLineComment = false; // end of line
    }

    if (s.empty()) cout << "Parentheses are balanced\n";
    else cout << "Invalid parentheses\n";

    file.close();
}
