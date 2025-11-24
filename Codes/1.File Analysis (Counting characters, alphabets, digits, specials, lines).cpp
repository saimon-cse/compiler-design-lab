#include<bits/stdc++.h>
using namespace std;

int main(){
  ifstream file("input.txt");
 
  if(!file){
    cout << "Error opening file\n";
    return 1;
  }
  
  char ch; 
  int alphabets=0, digits=0, specials=0, lines=0, characters=0;
  
  while(file.get(ch)){
    // if(ch >= 'A' || ch <= 'Z' || ch >= 'a' || ch <= 'z') alphabets++;
    characters++;
    if(isalpha(ch)) alphabets++;
    else if(isdigit(ch)) digits++;
    else if(ch == '\n') lines++;
    else specials++;
  }
  
  
  cout << "Alphabets: " << alphabets << endl;
  cout << "Digits: " << digits << endl;
  cout << "Specials: " << specials << endl;
  cout << "lines: " << lines << endl;
  cout << "Characters: " << characters << endl;
  
}