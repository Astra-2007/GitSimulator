#include "Directory.h"

Directory::Directory(string dirName, Directory* parentDir)
{
    name = dirName;
    parent = parentDir;
}

string Directory::getName()
{
    return name;
}

Directory* Directory::getParent()
{
    return parent;
}

void Directory::addDirectory(Directory* dir)
{
    directories.push_back(dir);
}

void Directory::addFile(File* file)
{
    files.push_back(file);
}

Directory* Directory::findDirectory(string dirName)
{
    for (int i = 0; i < directories.size(); i++)
    {
        if (directories[i]->getName() == dirName)
            return directories[i];
    }

    return nullptr;
}

File* Directory::findFile(string fileName)
{
    for (int i = 0; i < files.size(); i++)
    {
        if (files[i]->getName() == fileName)
            return files[i];
    }

    return nullptr;
}
string Directory::getPath()
{
    if (parent == nullptr)
    {
        return "/";
    }

    if (parent->getPath() == "/")
    {
        return "/" + name;
    }

    return parent->getPath() + "/" + name;
}
vector<Directory*> Directory::getDirectories()
{
    return directories;
}

vector<File*> Directory::getFiles()
{
    return files;
}
void Directory::removeFile(string fileName)
{
    for (int i = 0; i < files.size(); i++)
    {
        if (files[i]->getName() == fileName)
        {
            delete files[i];
            files.erase(files.begin() + i);
            return;
        }
    }
}