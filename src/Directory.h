#ifndef DIRECTORY_H
#define DIRECTORY_H
#include "File.h"

#include <string>
#include <vector>

using namespace std;

class Directory
{
private:
    string name;
    Directory* parent;
    vector<Directory*> directories;
    vector<File*> files;

public:
    Directory(string dirName, Directory* parentDir = nullptr);

    string getName();
    Directory* getParent();

    void addDirectory(Directory* dir);
    void addFile(File* file);

    Directory* findDirectory(string dirName);
    File* findFile(string fileName);
    string getPath();
    vector<Directory*> getDirectories();
vector<File*> getFiles();
void removeFile(string fileName);
};

#endif