#include "Commit.h"

Commit::Commit(
    int commitId,
    vector<int> parents,
    string commitMessage,
    string name,
    string email,
    string time,
    map<string, vector<string>> filesSnapshot
)
{
    id = commitId;
    parentIds = parents;

    message = commitMessage;
    authorName = name;
    authorEmail = email;
    timestamp = time;

    snapshot = filesSnapshot;
}

int Commit::getId()
{
    return id;
}

vector<int> Commit::getParentIds()
{
    return parentIds;
}

string Commit::getMessage()
{
    return message;
}

string Commit::getAuthorName()
{
    return authorName;
}

string Commit::getAuthorEmail()
{
    return authorEmail;
}

string Commit::getTimestamp()
{
    return timestamp;
}

map<string, vector<string>> Commit::getSnapshot()
{
    return snapshot;
}