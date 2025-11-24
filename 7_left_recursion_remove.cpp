#include <bits/stdc++.h>
using namespace std;

// Remove immediate left recursion for a single non-terminal
void removeLeftRecursion(string nonTerminal, vector<string> productions) {
    vector<string> alpha; // productions that start with nonTerminal
    vector<string> beta;  // productions that do not start with nonTerminal

    for (string prod : productions) {
        if (prod[0] == nonTerminal[0]) {
            alpha.push_back(prod.substr(1)); // remove the left recursion
        } else {
            beta.push_back(prod);
        }
    }

    if (alpha.empty()) {
        // No left recursion
        cout << nonTerminal << " -> ";
        for (int i = 0; i < productions.size(); i++) {
            cout << productions[i];
            if (i != productions.size() - 1) cout << " | ";
        }
        cout << endl;
        return;
    }

    string newNonTerminal = nonTerminal + "'";
    // Print new productions
    cout << nonTerminal << " -> ";
    for (int i = 0; i < beta.size(); i++) {
        cout << beta[i] << newNonTerminal;
        if (i != beta.size() - 1) cout << " | ";
    }
    cout << endl;

    cout << newNonTerminal << " -> ";
    for (int i = 0; i < alpha.size(); i++) {
        cout << alpha[i] << newNonTerminal;
        if (i != alpha.size() - 1) cout << " | ";
    }
    cout << " | ε" << endl; // epsilon
}

int main() {
    int n;
    cout << "Enter number of non-terminals: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++) {
        string line;
        cout << "Enter production for non-terminal " << i + 1 << " (format A->α|β): ";
        getline(cin, line);

        size_t arrow = line.find("->");
        string nonTerminal = line.substr(0, arrow);
        string rhs = line.substr(arrow + 2);

        vector<string> productions;
        stringstream ss(rhs);
        string prod;
        while (getline(ss, prod, '|')) {
            productions.push_back(prod);
        }

        removeLeftRecursion(nonTerminal, productions);
    }
}
