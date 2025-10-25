
/*
 *
 *
 * Template file.
 * You will need to add more code here to execute the command table.
 *
 * NOTE: You are responsible for fixing any bugs this code may have!
 *
 */
#include <fstream>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>
#include <time.h>
#include <glob.h>
#include <wordexp.h>
#include <vector>
#include <string>
#include <cctype>
#include <iostream>
#include <sstream>
#include "command.h"
#include "tokenizer.h"

using namespace std;
void parse(std::vector<Token> &tokens)
{

    Command currentCommand;
    SimpleCommand *currentSimpleCommand = new SimpleCommand();
    if (tokens.size() == 0)
    {
        cout << "please insert command";
        return;
    }
    for (int i = 0; i < tokens.size(); i++)
    {
        if (tokens[i].type == TOKEN_COMMAND || tokens[i].type == TOKEN_PIPE)
        {
            if (currentSimpleCommand->_numberOfArguments != 0)
            {
                currentCommand.insertSimpleCommand(currentSimpleCommand);
                currentSimpleCommand = new SimpleCommand();
            }
            if (tokens[i].type == TOKEN_COMMAND)
                currentSimpleCommand->insertArgument((strdup(tokens[i].value.c_str())));
        }
        else if (tokens[i].type == TOKEN_ARGUMENT)
        {
            currentSimpleCommand->insertArgument((strdup(tokens[i].value.c_str())));
        }

        else if (tokens[i].type == TOKEN_REDIRECT)
        {
            if (tokens.size() > i + 1)
            {
                currentCommand._outFile = (strdup(tokens[i + 1].value.c_str()));
                i++;
            }
        }

        else if (tokens[i].type == TOKEN_BACKGROUND)
        {
            currentCommand._background++;
        }

        else if (tokens[i].type == TOKEN_INPUT)
        {
            if (tokens.size() > i + 1)
            {
                currentCommand._inputFile = (strdup(tokens[i + 1].value.c_str()));
                i++;
            }
        }

        else if (tokens[i].type == TOKEN_APPEND)
        {
            currentCommand._append++;
            if (tokens.size() > i + 1)
            {
                currentCommand._outFile = strdup(tokens[i + 1].value.c_str());
                i++;
            }
        }
        else if (tokens[i].type == TOKEN_ERROR)
        {
            if (tokens.size() > i + 1)
            {
                currentCommand._errFile = strdup(tokens[i + 1].value.c_str());
                i++;
            }
        }
        else if (tokens[i].type == TOKEN_REDIRECT_AND_ERROR)
        {
            if (tokens.size() > i + 1)
            {
                currentCommand._errFile = strdup(tokens[i + 1].value.c_str());
                currentCommand._outFile = strdup(tokens[i + 1].value.c_str());
                currentCommand._out_error++;
                i++;
            }
        }
    }
    if (currentSimpleCommand->_numberOfArguments != 0)
    {
        currentCommand.insertSimpleCommand(currentSimpleCommand);
    }
    currentCommand.execute();
    /*
      Implement this function
      you must parse for all possible tokens scenario
      right now command.execute only print the format , you will inject it in your logic.

    */
}

SimpleCommand::SimpleCommand()
{
    _numberOfAvailableArguments = 5;
    _numberOfArguments = 0;
    _arguments = (char **)malloc(_numberOfAvailableArguments * sizeof(char *));
}

void SimpleCommand::insertArgument(char *argument)
{
    if (_numberOfAvailableArguments == _numberOfArguments + 1)
    {
        _numberOfAvailableArguments *= 2;
        _arguments = (char **)realloc(_arguments,
                                      _numberOfAvailableArguments * sizeof(char *));
    }

    _arguments[_numberOfArguments] = argument;
    _arguments[_numberOfArguments + 1] = NULL;

    _numberOfArguments++;
}

Command::Command()
{
    _numberOfAvailableSimpleCommands = 1;
    _numberOfSimpleCommands = 0;
    _simpleCommands = (SimpleCommand **)
        malloc(_numberOfSimpleCommands * sizeof(SimpleCommand *));
    _outFile = 0;
    _inputFile = 0;
    _errFile = 0;
    _background = 0;
}

void Command::insertSimpleCommand(SimpleCommand *simpleCommand)
{
    if (_numberOfAvailableSimpleCommands == _numberOfSimpleCommands)
    {
        _numberOfAvailableSimpleCommands *= 2;
        _simpleCommands = (SimpleCommand **)realloc(_simpleCommands,
                                                    _numberOfAvailableSimpleCommands * sizeof(SimpleCommand *));
    }

    _simpleCommands[_numberOfSimpleCommands] = simpleCommand;
    _numberOfSimpleCommands++;
}

void Command::clear()
{
    for (int i = 0; i < _numberOfSimpleCommands; i++)
    {
        for (int j = 0; j < _simpleCommands[i]->_numberOfArguments; j++)
        {
            free(_simpleCommands[i]->_arguments[j]);
        }

        free(_simpleCommands[i]->_arguments);
        free(_simpleCommands[i]);
    }

    if (_outFile)
    {
        free(_outFile);
    }

    if (_inputFile)
    {
        free(_inputFile);
    }

    if (_errFile)
    {
        free(_errFile);
    }

    _numberOfSimpleCommands = 0;
    _outFile = 0;
    _inputFile = 0;
    _errFile = 0;
    _background = 0;
    _background = 0;
    _append = 0;
    _out_error = 0;
}

void Command::print()
{
    printf("\n\n");
    printf("              COMMAND TABLE                \n");
    printf("\n");
    printf("  #   Simple Commands\n");
    printf("  --- ----------------------------------------------------------\n");
    for (int i = 0; i < _numberOfSimpleCommands; i++)
    {
        printf("  %-3d ", i);
        for (int j = 0; j < _simpleCommands[i]->_numberOfArguments; j++)
        {
            printf("\"%s\" \t", _simpleCommands[i]->_arguments[j]);
        }
    }

    printf("\n\n");
    printf("  Output       Input        Error        Err&Out       Background\n");
    printf("  ------------ ------------ ------------ ------------ ------------\n");
    printf("  %-12s %-12s %-12s %-12s %-12s\n", _outFile ? _outFile : "default",
           _inputFile ? _inputFile : "default", _errFile ? _errFile : "default", _out_error == 1 ? _errFile : "default", _background ? "YES" : "NO");
    printf("\n\n");
}
void log_to_file(int pid ){
      int fd = open("log.txt", O_WRONLY | O_CREAT | O_APPEND, 0666);
        if (fd >= 0) {
            char buffer[100];
            int len = snprintf(buffer, sizeof(buffer), "Child with PID %d terminated\n", pid);
            write(fd, buffer, len);
            close(fd);
        }
}

void sigchld_handler(int signo) {
    int status;
    pid_t pid;
   while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
       log_to_file(pid);
    }
}


void Command::execute()
{
    print();
    signal(SIGCHLD, sigchld_handler);
    int no_pipes = _numberOfSimpleCommands - 1;
    int prev_pipe[2] = {-1, -1};
    int next_pipe[2] = {-1, -1};
    bool old = false;
    for (int i = 0; i < _numberOfSimpleCommands; i++)
    {
        signal(SIGINT, SIG_IGN);
        SimpleCommand *curr_simple = _simpleCommands[i];
        char **args = curr_simple->_arguments;
        // idonot need fork a child process to do the exit as it'snot a command
        if (!strcmp(args[0], "exit"))
        {
            cout << "Goodbye! \n";
            exit(0);
        }
        if (!strcmp(args[0], "cd"))
        {
            char *dir = nullptr;
            if (args[1] == NULL)
            {
                // getenv --> return the value of enviroment name
                dir = getenv("HOME");
            }
            else{
                dir = args[1];
            }
            // chdir command return integer return 0 on success -1 on error
            int state = chdir(dir);
            if (state == 0)
            {
                cout << "Changing to directory '" << dir <<"'\n";
                char cwd[1024];
                getcwd(cwd, sizeof(cwd));
                cout << "You are now in " << cwd << "\n";
                break;
            }
            else
            {
                perror("change directory failed");
            }
            continue;
        }
        if (i < _numberOfSimpleCommands - 1)
        {
            if (pipe(next_pipe) == -1)
            {
                perror("pipe fail");
                exit(1);
            }
        }

        pid_t pid;
        pid = fork();
        if (pid == 0)
        {
            if (old)
            {
                // read mode from PREV pipe
                if (dup2(prev_pipe[0], STDIN_FILENO) == -1)
                {
                    perror("prev pipe read error");
                    exit(1);
                }
                close(prev_pipe[0]);
                close(prev_pipe[1]);
            }
            // check if there is pipe next and command after it echo"hello" | ????????
            if (i < _numberOfSimpleCommands - 1)
            {
                if (dup2(next_pipe[1], STDOUT_FILENO) == -1)
                {
                    perror("next pipe write error");
                    exit(1);
                }
                close(next_pipe[0]);
                close(next_pipe[1]);
            }

            if (_errFile)
            {
                // 0644 is the file permision when created
                // open file for write only O_wrongly
                int fd = open(_errFile, O_WRONLY | O_CREAT | O_TRUNC, 0666);
                if (fd < 0)
                {
                    perror("open error");
                    exit(1);
                }
                dup2(fd, 2);
                close(fd);
            }
            if (_outFile)
            {
                int f;
                if (_append)
                {
                    f = O_WRONLY | O_CREAT | O_APPEND;
                }
                else
                {
                    f = O_WRONLY | O_CREAT | O_TRUNC;
                }
                int fd = open(_outFile, f, 0666);
                if (fd < 0)
                {
                    perror("open output");
                    exit(1);
                }
                if (dup2(fd, STDOUT_FILENO) == -1)
                {
                    perror("dup2 output");
                    exit(1);
                }
                close(fd);
            }
            if (_inputFile)
            {

                int fd = open(_inputFile, O_RDONLY);
                if (fd < 0)
                {
                    perror("open input");
                    exit(1);
                }
                if (dup2(fd, STDIN_FILENO) == -1)
                {
                    perror("dup2 input");
                    exit(1);
                }
                close(fd);
            }

            execvp(args[0], args);
            exit(1);
        }
        if (old)
        {
            close(prev_pipe[0]);
            close(prev_pipe[1]);
        }
        // if i have next pipe swap content and make boolean old = true
        if (i < _numberOfSimpleCommands - 1)
        {
            prev_pipe[0] = next_pipe[0];
            prev_pipe[1] = next_pipe[1];
            old = true;
            next_pipe[0] = next_pipe[1] = -1;
        }
        else
        {
            old = false;
        }
        if (!_background)
        {
            signal(SIGINT, SIG_IGN);
            waitpid(pid, NULL, 0);
            log_to_file(pid);
   
    }
        }
    
    clear();
    prompt();
}

void Command::prompt()
{
    printf("myshell>");
    fflush(stdout);
    std::string input;
    while (true)
    {
        std::getline(std::cin, input);
        std::vector<Token> tokens = tokenize(input);
        parse(tokens);
    }
}

Command Command::_currentCommand;
SimpleCommand *Command::_currentSimpleCommand;

int main()
{

    Command::_currentCommand.prompt();
    return 0;
}
