#include <iostream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;
vector<string> parse(const std::string& input){
    vector<string> tokens;
    stringstream ss(input);
    string word;

    while (ss >> word) {
        tokens.push_back(word);
    }

    return tokens;

}
