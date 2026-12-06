

#include <iostream>
#include <string>
#include <sstream>
#include "FileSystem.h"

using namespace std;

int main()
{
    FileSystem fs;

    string line;
    string command;
    string argument;

    while (true)
    {
        cout << fs.pwd() << " > ";

        if (!getline(cin, line))
            break;

        stringstream input(line);
        input >> command;

        if (command == "exit")
        {
            break;
        }
        else if (command == "pwd")
        {
            cout << fs.pwd() << endl;
        }
        else if (command == "ls")
        {
            fs.ls();
        }
        else if (command == "mkdir")
        {
            input >> argument;
            try { fs.mkdir(argument); }
            catch (const char* error) { cout << error << endl; }
        }
        else if (command == "cd")
        {
            input >> argument;
            try { fs.cd(argument); }
            catch (const char* error) { cout << error << endl; }
        }
        else if (command == "touch")
        {
            input >> argument;
            try { fs.touch(argument); }
            catch (const char* error) { cout << error << endl; }
        }
        else if (command == "cat")
        {
            input >> argument;
            try { fs.cat(argument); }
            catch (const char* error) { cout << error << endl; }
        }
        else if (command == "echo")
        {
            string text;
            string operation;
            string fileName;
            char quote;

            input >> ws;
            input.get(quote);

            if (quote != '"')
            {
                cout << "Use quotation marks!" << endl;
                continue;
            }

            getline(input, text, '"');
            input >> operation >> fileName;

            if (operation != ">" && operation != ">>")
            {
                cout << "Invalid operation!" << endl;
                continue;
            }

            if (fileName.empty())
            {
                cout << "File name is missing!" << endl;
                continue;
            }

            try
            {
                fs.echo(text, fileName, operation == ">>");
            }
            catch (const char* error)
            {
                cout << error << endl;
            }
        }
        else if (command == "rm")
        {
            input >> argument;
            try { fs.rm(argument); }
            catch (const char* error) { cout << error << endl; }
        }
        else if (command == "help")
        {
            cout << "mkdir, cd, pwd, ls, touch, cat, echo, rm, exit" << endl;
        }
        else
        {
            cout << "Unknown command!" << endl;
        }

        command = "";
        argument = "";
    }

    return 0};

