#include "File.h"

File::File(string fileName)
{
    name = fileName;
}

string File::getName()
{
    return name;
}

vector<string> File::getContent()
{
    return content;
}

void File::setContent(vector<string> newContent)
{
    content = newContent;
}

void File::appendLine(string line)
{
    content.push_back(line);
}