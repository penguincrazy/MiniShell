#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>      
#include <sys/wait.h> 
#include <cstdlib>
#include <fcntl.h>

using namespace std;
void execute(const vector<string> &tokens){
    if(tokens.empty()) return;
    vector<char*> args;
    string outputFile;
    string inputFile;
    bool append=false;
    for(int i=0;i<tokens.size();i++){
        if(tokens[i]==">>"){
            if(i+1<tokens.size()){
                outputFile=tokens[i+1];
                append=true;
                i++;
                continue;

            }
            else {
                cerr<<"Syntax error: missing output file\n";
                return;
            }
        }
        if(tokens[i]==">"){
            if(i+1<tokens.size()){
                outputFile=tokens[i+1];
                i++;
                continue;

            }
            else {
                cerr<<"Syntax error: missing output file\n";
                return;
            }
        }
        if(tokens[i]=="<"){
            if(i+1<tokens.size()){
                inputFile=tokens[i+1];
                i++;
                continue;

            }
            else {
                cerr<<"Syntax error: missing intput file\n";
                return;
            }
        }
        else{
            args.push_back(const_cast<char*>(tokens[i].c_str()));

        }
    }
    args.push_back(nullptr);
    pid_t pid = fork();

    if (pid == 0)
    {
        if(!outputFile.empty()){
            int flags = O_WRONLY | O_CREAT;
            if (append) flags |= O_APPEND;
            else flags |= O_TRUNC;

            int fd = open(outputFile.c_str(), flags, 0644);
            
            if (fd == -1){
                perror("open");
                exit(1);
            }

            if (dup2(fd, STDOUT_FILENO) == -1){
                perror("dup2");
                close(fd);
                exit(1);
            }
            close(fd);

        }
        if(!inputFile.empty()){
            int fd = open(inputFile.c_str(),
              O_RDONLY);
            if (fd == -1){
                perror("open");
                exit(1);
            }

            if (dup2(fd, STDIN_FILENO) == -1){
                perror("dup2");
                close(fd);
                exit(1);
            }
            close(fd);

        }

        execvp(args[0],args.data());
        perror("execvp");
        exit(1);
    }
    else if (pid > 0)
    {
        int status;
        waitpid(pid, &status, 0);
        
    }
    else
    {
        cerr << "Fork failed!" << endl;
    }



}