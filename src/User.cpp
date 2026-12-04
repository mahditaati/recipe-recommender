#include "User.hpp"

using namespace std;

User::User()
{
    username = "";
    password = "";
    role = "";
}

User::User(string username, string password, string role)
{
    this->username = username;
    this->password = password;
    this->role = role;
}

string User::getUsername() const { return username; }
string User::getPassword() const { return password; }
string User::getRole() const { return role; }
