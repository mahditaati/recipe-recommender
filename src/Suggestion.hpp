#ifndef SUGGESTION_HPP
#define SUGGESTION_HPP

#include <string>

using namespace std;

class Suggestion
{
public:
    Suggestion();
    Suggestion(string username, string action, string recipeName, string ingredientName, int amount);

    string getUsername() const;
    string getAction() const;
    string getRecipeName() const;
    string getIngredientName() const;
    int getAmount() const;

private:
    string username;
    string action;
    string recipeName;
    string ingredientName;
    int amount;
};

#endif