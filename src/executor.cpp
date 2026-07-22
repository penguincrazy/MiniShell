#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>      
#include <sys/wait.h> 


using namespace std;
void execute(const vector<string> &tokens){
    if(tokens.empty()) return;
    vector<char*> args;

    for (const string& token : tokens){
        args.push_back(const_cast<char*>(token.c_str()));
    }

    args.push_back(nullptr);
    pid_t pid = fork();

    if (pid == 0)
    {
        execvp(args[0],args.data());
        perror("execvp");
        exit(1);
    }
    else if (pid > 0)
    {
        wait(nullptr);
        
    }
    else
    {
        cerr << "Fork failed!" << endl;
    }



}