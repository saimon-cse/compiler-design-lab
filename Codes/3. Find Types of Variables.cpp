#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

int main() {
    ifstream file("test.c");
    string type, var;
    // while(file >> type) {
    //     // if(type=="int" || type=="float" || type=="char") {
    //     //     while(file >> var) {
    //     //         if(var.back()==';' || var.back()==',') var.pop_back();
    //     //         cout << "Variable: " << var << " Type: " << type << endl;
    //     //         if(var.find(';') != string::npos) break;
    //     //     }
    //     // }
    //     cout << type << endl;
    // }
    
    // string type, var;
    while(file >> type){
      if(type == "int" || type == "float" || type == "char" || type == "bool"){
        while(file >> var){
          if(var.back() == ';' || var.back() == ',') var.pop_back();
          cout << "Variable: " << var << "\tType: " << type << endl;
          
          if(var.find(';') != string::npos) break;
        }
      }
    }
}
