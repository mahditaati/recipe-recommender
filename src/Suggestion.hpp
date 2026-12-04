#ifndef SUGGESTION_HPP
#define SUGGESTION_HPP

#include <string>

class Suggestion
{
public:
    Suggestion();
    Suggestion(std::string username, std::string action, std::string recipeName, std::string ingredientName, int amount);

    std::string getUsername() const;
    std::string getAction() const;
    std::string getRecipeName() const;
    std::string getIngredientName() const;
    int getAmount() const;

private:
    std::string username;
    std::string action;
    std::string recipeName;
    std::string ingredientName;
    int amount;
};

#endif
