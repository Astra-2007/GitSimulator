#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include "Directory.h"

class FileSystem
{
private:
    Directory* root;
    Directory* currentDirectory;

public:
    FileSystem();
     Directory* getRoot();
    string pwd();
    void mkdir(string name);
    void cd(string path);
    void ls();
    void touch(string name);
    void cat(string name);
    void rm(string name);
    void echo(string text, string fileName, bool append);
};

#endif