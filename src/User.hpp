#ifndef USER_HPP
#define USER_HPP

#include <string>
using namespace std;

class User {
public:
    User();
    User(string username, string password, string role);

    string getUsername() const;
    string getPassword() const;
    string getRole() const;

private:
    string username;
    string password;
    string role;
};

#endif
