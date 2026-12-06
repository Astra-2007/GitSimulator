
#ifndef COMMIT_H
#define COMMIT_H

#include <string>
#include <vector>
#include <map>

using namespace std;

class Commit
{
private:
    int id;
    vector<int> parentIds;

    string message;
    string authorName;
    string authorEmail;
    string timestamp;

    map<string, vector<string>> snapshot;

public:
    Commit(
        int commitId,
        vector<int> parents,
        string commitMessage,
        string name,
        string email,
        string time,
        map<string, vector<string>> filesSnapshot
    );

    int getId();
    vector<int> getParentIds();

    string getMessage();
    string getAuthorName();
    string getAuthorEmail();
    string getTimestamp();

    map<string, vector<string>> getSnapshot();
};

#endif