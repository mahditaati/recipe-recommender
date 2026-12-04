#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <string>
#include <map>

class Command
{
public:
    Command();
    Command(std::string method, std::string name, std::map<std::string, std::string> args);

    std::string getMethod() const;
    std::string getName() const;
    std::map<std::string, std::string> getArgs() const;

private:
    std::string method;
    std::string name;
    std::map<std::string, std::string> args;
};

#endif
