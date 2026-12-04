#include "Command.hpp"

using namespace std;

Command::Command()
{
    method = "";
    name = "";
}

Command::Command(string method, string name, map<string, string> args)
{
    this->method = method;
    this->name = name;
    this->args = args;
}

string Command::getMethod() const { return method; }
string Command::getName() const { return name; }
map<string, string> Command::getArgs() const { return args; }
