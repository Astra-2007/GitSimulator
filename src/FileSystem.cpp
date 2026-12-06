

#include "FileSystem.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>

FileSystem::FileSystem()
{
    root = new Directory("/");
    currentDirectory = root;
}

string FileSystem::pwd()
{
    return currentDirectory->getPath();
}

void FileSystem::mkdir(string name)
{
    if (currentDirectory->findDirectory(name) != nullptr)
    {
        throw "Directory already exists!";
    }

    if (currentDirectory->findFile(name) != nullptr)
    {
        throw "A file with this name already exists!";
    }

    Directory* newDirectory = new Directory(name, currentDirectory);
    currentDirectory->addDirectory(newDirectory);
}

void FileSystem::cd(string path)
{
    if (path.empty())
    {
        throw "Invalid path!";
    }

    Directory* target;

    if (path[0] == '/')
    {
        target = root;
    }
    else
    {
        target = currentDirectory;
    }

    string part = "";
    stringstream ss(path);

    while (getline(ss, part, '/'))
    {
        if (part == "" || part == ".")
        {
            continue;
        }

        if (part == "..")
        {
            if (target->getParent() != nullptr)
            {
                target = target->getParent();
            }
        }
        else
        {
            Directory* next = target->findDirectory(part);

            if (next == nullptr)
            {
                throw "Directory not found!";
            }

            target = next;
        }
    }

    currentDirectory = target;
}

void FileSystem::ls()
{
    vector<string> names;

    vector<Directory*> dirs = currentDirectory->getDirectories();
    vector<File*> files = currentDirectory->getFiles();

    for (int i = 0; i < dirs.size(); i++)
    {
        names.push_back(dirs[i]->getName());
    }

    for (int i = 0; i < files.size(); i++)
    {
        names.push_back(files[i]->getName());
    }

    sort(names.begin(), names.end());

    for (int i = 0; i < names.size(); i++)
    {
        cout << names[i] << endl;
    }
}

void FileSystem::touch(string name)
{
    if (currentDirectory->findDirectory(name) != nullptr)
    {
        throw "A directory with this name already exists!";
    }

    if (currentDirectory->findFile(name) != nullptr)
    {
        return;
    }

    File* newFile = new File(name);
    currentDirectory->addFile(newFile);
}

void FileSystem::cat(string name)
{
    File* file = currentDirectory->findFile(name);

    if (file == nullptr)
    {
        throw "File not found!";
    }

    vector<string> content = file->getContent();

    for (int i = 0; i < content.size(); i++)
    {
        cout << content[i] << endl;
    }
}

void FileSystem::rm(string name)
{
    if (currentDirectory->findDirectory(name) != nullptr)
    {
        throw "Cannot remove a directory!";
    }

    if (currentDirectory->findFile(name) == nullptr)
    {
        throw "File not found!";
    }

    currentDirectory->removeFile(name);
}

void FileSystem::echo(string text, string fileName, bool append)
{
    File* file = currentDirectory->findFile(fileName);

    if (currentDirectory->findDirectory(fileName) != nullptr)
    {
        throw "A directory with this name already exists!";
    }

    if (file == nullptr)
    {
        file = new File(fileName);
        currentDirectory->addFile(file);
    }

    if (append == true)
    {
        file->appendLine(text);
    }
    else
    {
        vector<string> content;
        content.push_back(text);
        file->setContent(content);
    }
}

Directory* FileSystem::getRoot()
{
    return root;
}
