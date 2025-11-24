#include <bits/stdc++.h>
using namespace std;

unordered_map<string, vector<string>> grammar;
unordered_map<string, set<string>> FIRST;
set<string> terminals;
set<string> nonTerminals;

bool isTerminal(const string &s) {
    return terminals.count(s) > 0;
}

set<string> computeFirst(const string &symbol) {
    if (isTerminal(symbol)) {
        return {symbol};
    }

    if (!FIRST[symbol].empty()) return FIRST[symbol];

    for (string production : grammar[symbol]) {
        stringstream ss(production);
        string token;
        vector<string> symbols;
        while (ss >> token) symbols.push_back(token);

        bool epsilonPossible = true;
        for (string sym : symbols) {
            set<string> firstSym = computeFirst(sym);
            for (string f : firstSym) {
                if (f != "ε") FIRST[symbol].insert(f);
            }
            if (firstSym.count("ε") == 0) {
                epsilonPossible = false;
                break;
            }
        }
        if (epsilonPossible) FIRST[symbol].insert("ε");
    }
    return FIRST[symbol];
}

int main() {
    int n;
    cout << "Enter number of non-terminals: ";
    cin >> n;
    cin.ignore();

    cout << "Enter grammar productions in format A->alpha1 alpha2 | beta1 beta2 ...\n";

    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);

        size_t arrow = line.find("->");
        string lhs = line.substr(0, arrow);
        lhs.erase(remove(lhs.begin(), lhs.end(), ' '), lhs.end());
        nonTerminals.insert(lhs);

        string rhs = line.substr(arrow + 2);
        stringstream ss(rhs);
        string prod;
        vector<string> productions;

        stringstream ss2(rhs);
        while (getline(ss2, prod, '|')) {
            string trimmed;
            for (char c : prod) if (c != ' ') trimmed += c;
            grammar[lhs].push_back(trimmed);
        }
    }

    cout << "\nEnter terminals separated by space: ";
    string termLine;
    getline(cin, termLine);
    stringstream ss(termLine);
    string t;
    while (ss >> t) terminals.insert(t);

    // Compute FIRST sets
    for (string nt : nonTerminals) {
        computeFirst(nt);
    }

    // Print FIRST sets
    for (string nt : nonTerminals) {
        cout << "FIRST(" << nt << ") = { ";
        for (auto f : FIRST[nt]) cout << f << " ";
        cout << "}\n";
    }
}
