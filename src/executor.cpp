#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <cstdlib>

using namespace std;

struct Command
{
    vector<string> args;
    string inputFile;
    string outputFile;
    bool append = false;
};

void runCommand(Command &cmd)
{
    if (!cmd.outputFile.empty())
    {
        int flags = O_WRONLY | O_CREAT;

        if (cmd.append)
            flags |= O_APPEND;
        else
            flags |= O_TRUNC;

        int fd = open(cmd.outputFile.c_str(), flags, 0644);

        if (fd == -1)
        {
            perror("open");
            exit(1);
        }

        if (dup2(fd, STDOUT_FILENO) == -1)
        {
            perror("dup2");
            close(fd);
            exit(1);
        }

        close(fd);
    }

    if (!cmd.inputFile.empty())
    {
        int fd = open(cmd.inputFile.c_str(), O_RDONLY);

        if (fd == -1)
        {
            perror("open");
            exit(1);
        }

        if (dup2(fd, STDIN_FILENO) == -1)
        {
            perror("dup2");
            close(fd);
            exit(1);
        }

        close(fd);
    }
    vector<char*> argv;

    for(auto &s : cmd.args){
        argv.push_back(const_cast<char*>(s.c_str()));
    }
    argv.push_back(nullptr);

    execvp(argv[0], argv.data());
    perror("execvp");
    exit(1);
}

void executeSimple(Command &cmd, bool background)
{
    pid_t pid = fork();

    if (pid == -1)
    {
        perror("fork");
        return;
    }

    if (pid == 0)
    {
        runCommand(cmd);
    }

    if (!background)
    {
        waitpid(pid, nullptr, 0);
    }
}
void executePipe(vector<Command> &commands, bool background)
{
    int n = commands.size();

    vector<array<int,2>> pipes;

    // Create all pipes
    for(int i = 0; i < n - 1; i++)
    {
        int fd[2];

        if(pipe(fd) == -1)
        {
            perror("pipe");
            return;
        }

        pipes.push_back({fd[0], fd[1]});
    }

    vector<pid_t> pids;

    // Create one child per command
    for(int i = 0; i < n; i++)
    {
        pid_t pid = fork();

        if(pid == -1)
        {
            perror("fork");
            return;
        }

        if(pid == 0)
        {
            // Read from previous pipe
            if(i > 0)
            {
                if(dup2(pipes[i-1][0], STDIN_FILENO) == -1)
                {
                    perror("dup2");
                    exit(1);
                }
            }

            // Write to next pipe
            if(i < n-1)
            {
                if(dup2(pipes[i][1], STDOUT_FILENO) == -1)
                {
                    perror("dup2");
                    exit(1);
                }
            }

            // Close every pipe
            for(auto &pipe : pipes)
            {
                close(pipe[0]);
                close(pipe[1]);
            }

            // Handles < > >> and execvp()
            runCommand(commands[i]);
        }

        pids.push_back(pid);
    }

    // Parent closes every pipe
    for(auto &pipe : pipes)
    {
        close(pipe[0]);
        close(pipe[1]);
    }

    if(!background)
    {
        for(pid_t pid : pids)
        {
            waitpid(pid, nullptr, 0);
        }
    }
}
void execute(const vector<string> &tokens)
{
    if (tokens.empty())
        return;

    vector<string> args = tokens;
    bool background = false;

    if (!args.empty() && args.back() == "&")
    {
        background = true;
        args.pop_back();
    }

    vector<Command> commands;
    Command current;

    for (size_t i = 0; i < args.size(); i++)
    {
        if (args[i] == "|")
        {
            if (current.args.empty())
            {
                cerr << "Syntax error: invalid use of '|'\n";
                return;
            }

            commands.push_back(current);
            current = Command();

            continue;
        }

        if (args[i] == "<")
        {
            if (i + 1 >= args.size())
            {
                cerr << "Syntax error: missing input file\n";
                return;
            }

            current.inputFile = args[++i];
            continue;
        }

        if (args[i] == ">")
        {
            if (i + 1 >= args.size())
            {
                cerr << "Syntax error: missing output file\n";
                return;
            }

            current.outputFile = args[++i];
            current.append = false;
            continue;
        }

        if (args[i] == ">>")
        {
            if (i + 1 >= args.size())
            {
                cerr << "Syntax error: missing output file\n";
                return;
            }

            current.outputFile = args[++i];
            current.append = true;
            continue;
        }

        current.args.push_back(args[i]);
    }

    if (current.args.empty())
    {
        cerr << "Syntax error: invalid use of '|'\n";
        return;
    }


    commands.push_back(current);

    if (commands.size() == 1)
    {
        executeSimple(commands[0], background);
    }
    else
    {
        executePipe(commands, background);
    }
}