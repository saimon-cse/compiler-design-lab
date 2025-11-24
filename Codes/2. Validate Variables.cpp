#include<bits/stdc++.h>
using namespace std;

bool isKeyword(string s){
  string keywords[] = {"int", "float", "bool"};
  
  for(auto str : keywords)
    if(str == s) return true;
  
  return false;
}

bool isValidateVariable(string var){
  if(isdigit(var[0])) return false;
  if(isKeyword(var)) return false;
  for(auto ch : var) 
    if(!isalnum(ch) && ch != '_') return false; 
    
  return true;
}



int main(){
  string var; 
  
  cout << "Enter variable name: ";
  cin >> var;
  
  cout << (isValidateVariable(var) ? "OK\n" : "Invalid\n");
  
}


