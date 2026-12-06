
#include "Repository.h"

#include <iostream>
#include <ctime>
#include <sstream>
#include <algorithm>

using namespace std;

// Constructor
Repository::Repository(FileSystem* fs)
{
    fileSystem = fs;

    userName = "";
    userEmail = "";

    initialized = false;

    headCommitId = -1;
    nextCommitId = 1;

    stagingArea.clear();
    stagedDeletions.clear();
    commits.clear();
}

// Set user information
void Repository::setConfig(string name, string email)
{
    userName = name;
    userEmail = email;
}

// Initialize repository
bool Repository::init()
{
    if (initialized || fileSystem == nullptr)
        return false;

    initialized = true;

    headCommitId = -1;
    nextCommitId = 1;

    stagingArea.clear();
    stagedDeletions.clear();
    commits.clear();

    return true;
}

// Collect all files recursively
void Repository::collectFiles(
    Directory* dir,
    string relativePath,
    map<string, vector<string>>& snapshot
)
{
    if (dir == nullptr)
        return;

    vector<File*> files = dir->getFiles();

    for (int i = 0; i < files.size(); i++)
    {
        if (files[i] == nullptr)
            continue;

        string path;

        if (relativePath.empty())
            path = files[i]->getName();
        else
            path = relativePath + "/" + files[i]->getName();

        snapshot[path] = files[i]->getContent();
    }

    vector<Directory*> directories = dir->getDirectories();

    for (int i = 0; i < directories.size(); i++)
    {
        if (directories[i] == nullptr)
            continue;

        string newPath;

        if (relativePath.empty())
            newPath = directories[i]->getName();
        else
            newPath = relativePath + "/" + directories[i]->getName();

        collectFiles(directories[i], newPath, snapshot);
    }
}

// Get current files from FileSystem
map<string, vector<string>> Repository::getWorkingSnapshot()
{
    map<string, vector<string>> snapshot;

    if (fileSystem == nullptr)
        return snapshot;

    collectFiles(fileSystem->getRoot(), "", snapshot);

    return snapshot;
}

// Find a commit by ID
Commit* Repository::findCommit(int id)
{
    for (int i = 0; i < commits.size(); i++)
    {
        if (commits[i].getId() == id)
            return &commits[i];
    }

    return nullptr;
}

// Get the snapshot of the latest commit
map<string, vector<string>> Repository::getHeadSnapshot()
{
    if (headCommitId == -1)
        return map<string, vector<string>>();

    Commit* head = findCommit(headCommitId);

    if (head == nullptr)
        return map<string, vector<string>>();

    return head->getSnapshot();
}

// Add one file to staging
bool Repository::add(string filePath)
{
    if (!initialized || filePath.empty())
        return false;

    // Remove leading slashes
    while (!filePath.empty() && filePath[0] == '/')
        filePath.erase(0, 1);

    if (filePath.empty())
        return false;

    map<string, vector<string>> working = getWorkingSnapshot();
    map<string, vector<string>> head = getHeadSnapshot();

    // File exists in working directory
    if (working.find(filePath) != working.end())
    {
        // If the file is identical to the committed version,
        // there is no staged change for this file.
        if (head.find(filePath) != head.end() &&
            head[filePath] == working[filePath])
        {
            stagingArea.erase(filePath);
            stagedDeletions.erase(filePath);
            return true;
        }

        stagingArea[filePath] = working[filePath];
        stagedDeletions.erase(filePath);

        return true;
    }

    // File does not exist in working directory.
    // If it was committed before, stage its deletion.
    if (head.find(filePath) != head.end())
    {
        stagingArea.erase(filePath);
        stagedDeletions.insert(filePath);

        return true;
    }

    // It was not committed and does not exist now.
    // Remove any previous staged addition for it.
    bool wasStaged = stagingArea.erase(filePath) > 0;
    stagedDeletions.erase(filePath);

    return wasStaged;
}

// Add all files and stage deletions
bool Repository::addAll()
{
    if (!initialized)
        return false;

    map<string, vector<string>> working = getWorkingSnapshot();
    map<string, vector<string>> head = getHeadSnapshot();

    stagingArea.clear();
    stagedDeletions.clear();

    // Stage new and modified files
    for (auto it = working.begin(); it != working.end(); ++it)
    {
        auto headFile = head.find(it->first);

        if (headFile == head.end() || headFile->second != it->second)
            stagingArea[it->first] = it->second;
    }

    // Stage deleted files
    for (auto it = head.begin(); it != head.end(); ++it)
    {
        if (working.find(it->first) == working.end())
            stagedDeletions.insert(it->first);
    }

    return true;
}

// Remove a file from staging
bool Repository::reset(string filePath)
{
    if (!initialized || filePath.empty())
        return false;

    // Remove leading slashes
    while (!filePath.empty() && filePath[0] == '/')
        filePath.erase(0, 1);

    if (filePath.empty())
        return false;

    bool found = false;

    if (stagingArea.erase(filePath) > 0)
        found = true;

    if (stagedDeletions.erase(filePath) > 0)
        found = true;

    return found;
}

// Create a new commit
bool Repository::commit(string message)
{
    if (!initialized)
        return false;

    if (userName.empty() || userEmail.empty())
        return false;

    if (message.empty())
        return false;

    if (stagingArea.empty() && stagedDeletions.empty())
        return false;

    // Start with the previous commit snapshot
    map<string, vector<string>> newSnapshot = getHeadSnapshot();

    // Apply staged additions and modifications
    for (auto it = stagingArea.begin(); it != stagingArea.end(); ++it)
        newSnapshot[it->first] = it->second;

    // Apply staged deletions
    for (auto it = stagedDeletions.begin(); it != stagedDeletions.end(); ++it)
        newSnapshot.erase(*it);

    // Do not create a commit if there is no actual change.
    // Keep staging unchanged in this case.
    if (newSnapshot == getHeadSnapshot())
        return false;

    // Get current date and time
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    string timestamp = "Unknown";

    if (localTime != nullptr)
    {
        stringstream ss;

        ss << localTime->tm_year + 1900 << "-"
           << localTime->tm_mon + 1 << "-"
           << localTime->tm_mday << " "
           << localTime->tm_hour << ":"
           << localTime->tm_min << ":"
           << localTime->tm_sec;

        timestamp = ss.str();
    }

    // Set parent commit
    vector<int> parents;

    if (headCommitId != -1)
        parents.push_back(headCommitId);

    // Create the new commit
    Commit newCommit(
        nextCommitId,
        parents,
        message,
        userName,
        userEmail,
        timestamp,
        newSnapshot
    );

    commits.push_back(newCommit);

    // Update HEAD
    headCommitId = nextCommitId;
    nextCommitId++;

    // Clear staging after successful commit
    stagingArea.clear();
    stagedDeletions.clear();

    return true;
}

// Display repository status
void Repository::status()
{
    if (!initialized)
    {
        cout << "Repository is not initialized." << endl;
        return;
    }

    map<string, vector<string>> head = getHeadSnapshot();
    map<string, vector<string>> working = getWorkingSnapshot();

    // Build the snapshot that represents the staged version
    map<string, vector<string>> staged = head;

    for (auto it = stagingArea.begin(); it != stagingArea.end(); ++it)
        staged[it->first] = it->second;

    for (auto it = stagedDeletions.begin(); it != stagedDeletions.end(); ++it)
        staged.erase(*it);

    cout << "Repository Status" << endl;
    cout << "-----------------" << endl;

    cout << "Branch: main" << endl;

    if (headCommitId == -1)
        cout << "No commits yet." << endl;
    else
        cout << "Current commit: " << headCommitId << endl;

    // Display staged changes
    cout << endl << "Staged changes:" << endl;

    bool hasStaged = false;

    for (auto it = stagingArea.begin(); it != stagingArea.end(); ++it)
    {
        auto headFile = head.find(it->first);

        if (headFile == head.end())
        {
            cout << "New file: " << it->first << endl;
            hasStaged = true;
        }
        else if (headFile->second != it->second)
        {
            cout << "Modified: " << it->first << endl;
            hasStaged = true;
        }
    }

    for (auto it = stagedDeletions.begin(); it != stagedDeletions.end(); ++it)
    {
        cout << "Deleted: " << *it << endl;
        hasStaged = true;
    }

    if (!hasStaged)
        cout << "No staged changes." << endl;

    // Display changes that have not been staged
    cout << endl << "Changes not staged:" << endl;

    bool hasUnstaged = false;

    // Check files that exist in the staged snapshot
    for (auto it = staged.begin(); it != staged.end(); ++it)
    {
        auto workingFile = working.find(it->first);

        if (workingFile == working.end())
        {
            cout << "Deleted: " << it->first << endl;
            hasUnstaged = true;
        }
        else if (workingFile->second != it->second)
        {
            cout << "Modified: " << it->first << endl;
            hasUnstaged = true;
        }
    }

    // Check files that exist in working directory but not in staged snapshot
    for (auto it = working.begin(); it != working.end(); ++it)
    {
        if (staged.find(it->first) == staged.end())
        {
            // A previously committed file that was staged for deletion
            // but exists again in the working directory.
            if (head.find(it->first) != head.end())
            {
                cout << "Restored (not staged): " << it->first << endl;
                hasUnstaged = true;
            }
        }
    }

    if (!hasUnstaged)
        cout << "No unstaged changes." << endl;

    // Display untracked files
    cout << endl << "Untracked files:" << endl;

    bool hasUntracked = false;

    for (auto it = working.begin(); it != working.end(); ++it)
    {
        if (head.find(it->first) == head.end() &&
            stagingArea.find(it->first) == stagingArea.end())
        {
            cout << it->first << endl;
            hasUntracked = true;
        }
    }

    if (!hasUntracked)
        cout << "No untracked files." << endl;
}

// Display commit history
void Repository::log()
{
    if (!initialized)
    {
        cout << "Repository is not initialized." << endl;
        return;
    }

    if (headCommitId == -1)
    {
        cout << "No commits yet." << endl;
        return;
    }

    int currentId = headCommitId;

    while (currentId != -1)
    {
        Commit* current = findCommit(currentId);

        if (current == nullptr)
            break;

        cout << "Commit: " << current->getId() << endl;

        cout << "Author: " << current->getAuthorName()
             << " <" << current->getAuthorEmail() << ">" << endl;

        cout << "Date: " << current->getTimestamp() << endl;
        cout << "Message: " << current->getMessage() << endl;

        cout << "------------------------" << endl;

        vector<int> parents = current->getParentIds();

        if (parents.empty())
            currentId = -1;
        else
            currentId = parents[0];
    }
}

// Compare staged files with working files
void Repository::diff()
{
    if (!initialized)
    {
        cout << "Repository is not initialized." << endl;
        return;
    }

    map<string, vector<string>> working = getWorkingSnapshot();
    map<string, vector<string>> head = getHeadSnapshot();

    map<string, vector<string>> staged = head;

    for (auto it = stagingArea.begin(); it != stagingArea.end(); ++it)
        staged[it->first] = it->second;

    for (auto it = stagedDeletions.begin(); it != stagedDeletions.end(); ++it)
        staged.erase(*it);

    bool anyDifference = false;

    // Compare staged files with their working versions
    for (auto it = staged.begin(); it != staged.end(); ++it)
    {
        string path = it->first;

        auto workingFile = working.find(path);

        if (workingFile == working.end())
        {
            cout << "--- " << path << endl;
            cout << "+++ deleted in working directory" << endl;

            anyDifference = true;
            continue;
        }

        vector<string> oldLines = it->second;
        vector<string> newLines = workingFile->second;

        if (oldLines == newLines)
            continue;

        cout << "--- " << path << endl;
        cout << "+++ " << path << endl;

        int maxLines = max(oldLines.size(), newLines.size());

        for (int i = 0; i < maxLines; i++)
        {
            if (i < oldLines.size() && i < newLines.size())
            {
                if (oldLines[i] != newLines[i])
                {
                    cout << "-" << oldLines[i] << endl;
                    cout << "+" << newLines[i] << endl;
                }
            }
            else if (i < oldLines.size())
            {
                cout << "-" << oldLines[i] << endl;
            }
            else
            {
                cout << "+" << newLines[i] << endl;
            }
        }

        anyDifference = true;
    }

    // Display untracked files
    for (auto it = working.begin(); it != working.end(); ++it)
    {
        if (staged.find(it->first) == staged.end())
        {
            cout << "Untracked: " << it->first << endl;
            anyDifference = true;
        }
    }

    if (!anyDifference)
        cout << "No differences found." << endl;
}
