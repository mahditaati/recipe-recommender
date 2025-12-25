#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <string>
#include <map>

using namespace std;

class Command
{
public:
    Command();
    Command(string method, string name, map<string, string> args);

    string getMethod() const;
    string getName() const;
    map<string, string> getArgs() const;

private:
    string method;
    string name;
    map<string, string> args;
};

#endif
