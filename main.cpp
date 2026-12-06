
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

#include "FileSystem.h"
#include "Repository.h"

using namespace std;

// Remove quotation marks from a string
string removeQuotes(string text)
{
    if (text.size() >= 2 &&
        text.front() == '"' &&
        text.back() == '"')
    {
        return text.substr(1, text.size() - 2);
    }

    return text;
}

int main()
{
    FileSystem fs;
    Repository repo(&fs);

    string line;
    string command;

    cout << "=================================" << endl;
    cout << "       GitSimulator Started      " << endl;
    cout << "=================================" << endl;
    cout << "Type help to see available commands." << endl;

    while (true)
    {
        cout << "\nGitSimulator> ";

        if (!getline(cin, line))
            break;

        stringstream input(line);
        command.clear();

        input >> command;

        if (command.empty())
            continue;

        // Exit
        if (command == "exit")
        {
            cout << "Goodbye!" << endl;
            break;
        }

        // Help
        else if (command == "help")
        {
            cout << "\nAvailable commands:" << endl;
            cout << "config \"name\" \"email\"" << endl;
            cout << "init" << endl;
            cout << "add <file>" << endl;
            cout << "add ." << endl;
            cout << "reset <file>" << endl;
            cout << "commit \"message\"" << endl;
            cout << "status" << endl;
            cout << "log" << endl;
            cout << "exit" << endl;
        }

        // Config
        else if (command == "config")
        {
            string name, email;

            if (!(input >> quoted(name) >> quoted(email)))
            {
                cout << "Usage: config \"name\" \"email\"" << endl;
                continue;
            }

            repo.setConfig(name, email);

            cout << "User configuration saved successfully." << endl;
        }

        // Init
        else if (command == "init")
        {
            if (repo.init())
                cout << "Repository initialized successfully." << endl;
            else
                cout << "Error: Repository is already initialized or FileSystem is invalid." << endl;
        }

        // Add
        else if (command == "add")
        {
            string filePath;

            if (!(input >> quoted(filePath)))
            {
                cout << "Error: Please specify a file." << endl;
                continue;
            }

            if (filePath == ".")
            {
                if (repo.addAll())
                    cout << "All changes staged successfully." << endl;
                else
                    cout << "Error: Could not stage changes." << endl;
            }
            else
            {
                if (repo.add(filePath))
                    cout << "File staged successfully." << endl;
                else
                    cout << "Error: File not found or could not be staged." << endl;
            }
        }

        // Reset
        else if (command == "reset")
        {
            string filePath;

            if (!(input >> quoted(filePath)))
            {
                cout << "Error: Please specify a file." << endl;
                continue;
            }

            if (repo.reset(filePath))
                cout << "File removed from staging." << endl;
            else
                cout << "Error: File was not found in staging." << endl;
        }

        // Commit
        else if (command == "commit")
        {
            string message;

            if (!(input >> quoted(message)))
            {
                cout << "Error: Please enter a commit message in quotes." << endl;
                continue;
            }

            if (message.empty())
            {
                cout << "Error: Commit message cannot be empty." << endl;
            }
            else if (repo.commit(message))
            {
                cout << "Commit created successfully." << endl;
            }
            else
            {
                cout << "Error: Commit failed. Check initialization, config and staged changes." << endl;
            }
        }

        // Status
        else if (command == "status")
        {
            repo.status();
        }

        // Log
        else if (command == "log")
        {
            repo.log();
        }

        // Unknown command
        else
        {
            cout << "Unknown command. Type help to see available commands." << endl;
        }
    }

    return 0;
}
