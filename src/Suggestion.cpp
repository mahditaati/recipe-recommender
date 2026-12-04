#include "Suggestion.hpp"

using namespace std;

Suggestion::Suggestion()
{
    username = "";
    action = "";
    recipeName = "";
    ingredientName = "";
    amount = 0;
}

Suggestion::Suggestion(string username, string action, string recipeName, string ingredientName, int amount)
{
    this->username = username;
    this->action = action;
    this->recipeName = recipeName;
    this->ingredientName = ingredientName;
    this->amount = amount;
}

string Suggestion::getUsername() const { return username; }
string Suggestion::getAction() const { return action; }
string Suggestion::getRecipeName() const { return recipeName; }
string Suggestion::getIngredientName() const { return ingredientName; }
int Suggestion::getAmount() const { return amount; }