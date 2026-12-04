#ifndef USER_HPP
#define USER_HPP

#include <string>

class User {
public:
    User();
    User(std::string username, std::string password, std::string role);

    std::string getUsername() const;
    std::string getPassword() const;
    std::string getRole() const;

private:
    std::string username;
    std::string password;
    std::string role;
};

#endif
