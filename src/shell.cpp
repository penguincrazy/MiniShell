#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <parser.h>
#include <executor.h>
#include <unistd.h>
using namespace std;
void shellloop(){
     string input;

    while (true) {
        cout << "myshell> ";

        getline(cin, input);

        if (input.empty())
            continue;
        
        vector<string> tokens = parse(input);
        if(tokens[0]=="exit"){
            cout<<"goodbye!\n";
            break;
        }
        if (tokens[0] == "cd"){
            if (tokens.size() == 1){
                char* home = getenv("HOME");

                if (home == nullptr){
                    cerr << "HOME not set\n";
                }
                else if (chdir(home) == -1){
                    perror("cd");
                }
            }
            else{
                if (chdir(tokens[1].c_str()) == -1){
                perror("cd");
                }
            }
        }
        else{
            execute(tokens);
        }
        cout << '\n';
    }
}