#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>      
#include <sys/wait.h> 
#include <cstdlib>
#include <fcntl.h>
#include <array>

using namespace std;
void executePipe(const vector<vector<char*>> &commands,bool bg){
    vector<array<int, 2>> pipes;
    for(int i=0;i<commands.size()-1;i++){
        int fd[2];
        if (pipe(fd) == -1){
            perror("pipe");
            return;
        }
        pipes.push_back({fd[0], fd[1]});
    }
    vector<pid_t> pids;
    for(int i=0;i<commands.size();i++){
        pid_t pid=fork();
        if (pid == -1){
            perror("fork");
            return;
        }
        pids.push_back(pid);
        if(pid==0){
            if(i<commands.size()-1){
                if(dup2(pipes[i][1], STDOUT_FILENO) == -1){
                    perror("dup2");
                    close(pipes[i][0]);
                    close(pipes[i][1]);
                    exit(1);
                }
            }
            if(i>0){
                if(dup2(pipes[i-1][0], STDIN_FILENO) == -1){
                    perror("dup2");
                    close(pipes[i-1][0]);
                    close(pipes[i-1][1]);
                    exit(1);
                }  
            }
            for(auto &pipe : pipes){
                close(pipe[0]);
                close(pipe[1]);
            }
            execvp(commands[i][0],commands[i].data());
            perror("execvp");
            exit(1);

        }  
    }
    for(auto &pipe : pipes){
        close(pipe[0]);
        close(pipe[1]);
    }
    if(!bg){
        for(pid_t pid : pids){
            waitpid(pid, nullptr, 0);
        }
    }

    
}
    
void executeSimple(const vector<string> &tokens,bool bg){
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
        if(!bg){
            int status;
            waitpid(pid, &status, 0);
        }
        
    }
    else
    {
        cerr << "Fork failed!" << endl;
    }



}
void execute(const vector<string>& tokens){
    if(tokens.empty()) return;
    vector<char*> current;
    vector<vector<char*>> commands;
    int n=tokens.size();
    bool hasbg=false;
    vector<string> args = tokens;
    if(args[n-1]=="&"){
        hasbg=true;
        args.pop_back();
    }
    

    for (auto &token : args){
        if (token == "|"){
            if (current.empty()) {
                cerr << "Syntax error: invalid use of '|'" << endl;
                return;
            }
            current.push_back(nullptr);
            commands.push_back(current);
            current.clear();
            continue;
        }
        current.push_back(const_cast<char*>(token.c_str()));
    }
    if (current.empty()) {
        cerr << "Syntax error: invalid use of '|'" << endl;
        return;
    }

    current.push_back(nullptr);
    commands.push_back(current);

    if (commands.size()>1){
        executePipe(commands,hasbg);
    }
    else{
        executeSimple(args,hasbg);
    }
}