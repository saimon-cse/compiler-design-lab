#include<bits/stdc++.h>
using namespace std;

int main(){
    string str;
    getline(cin, str);

    int digit = 0;
    int special = 0;
    int alpha = 0;
    int space = 0;


    for(int i=0; i<str.size(); i++){
        if(isdigit(str[i])) digit++;
        else if(isalpha(str[i])) alpha++;
        else if(isalnum(str[i])) special++;
        else if(isblank(str[i])) space++;
    }

    cout << "Digit: " << digit << "\nAlphabet: " << alpha << "\nSpecial Char: " << special << "\nWhite Space: " << space << endl;


}