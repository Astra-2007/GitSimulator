#ifndef FILE_H
#define FILE_H

#include <string>
#include <vector>

using namespace std;

class File
{
private:
    string name;
    vector<string> content;

public:
    File(string fileName);

    string getName();
    vector<string> getContent();

    void setContent(vector<string> newContent);
    void appendLine(string line);
};

#endif