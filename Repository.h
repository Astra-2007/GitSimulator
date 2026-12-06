
#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <string>
#include <vector>
#include <map>
#include <set>

#include "Commit.h"
#include "FileSystem.h"

using namespace std;

class Repository
{
private:
    FileSystem* fileSystem;

    string userName;
    string userEmail;

    bool initialized;

    map<string, vector<string>> stagingArea;
    set<string> stagedDeletions;

    vector<Commit> commits;

    int headCommitId;
    int nextCommitId;

    map<string, vector<string>> getWorkingSnapshot();

    void collectFiles(
        Directory* dir,
        string relativePath,
        map<string, vector<string>>& snapshot
    );

    map<string, vector<string>> getHeadSnapshot();

    Commit* findCommit(int id);

public:
    Repository(FileSystem* fs);

    void setConfig(string name, string email);

    bool init();

    bool add(string filePath);
    bool addAll();

    bool reset(string filePath);

    bool commit(string message);

    void status();
    void log();

    void diff();
};

#endif
