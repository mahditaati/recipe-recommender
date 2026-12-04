#include "Recipe.hpp"
#include "Utils.hpp"

using namespace std;

Recipe::Recipe()
{
    name = "";
    likes = 0;
    owner = "";
}

Recipe::Recipe(string name, map<string, int> ingredients, vector<pair<string, int>> ordered, vector<string> steps)
{
    this->name = name;
    this->ingredients = ingredients;
    this->ingredientsOrdered = ordered;
    this->steps = steps;
    this->likes = 0;
    this->owner = "";
}

string Recipe::getName() const { return name; }
map<string, int> Recipe::getIngredients() const { return ingredients; }
vector<pair<string, int>> Recipe::getIngredientsOrdered() const { return ingredientsOrdered; }
vector<string> Recipe::getSteps() const { return steps; }

int Recipe::calculateCalories(const map<string, Ingredient> &allIngredients) const
{
    int total = 0;

    for (auto it = ingredients.begin(); it != ingredients.end(); it++)
    {
        string name = it->first;
        int amount = it->second;

        if (allIngredients.find(name) != allIngredients.end())
            total += allIngredients.at(name).getTotalCalories(amount);
    }

    return total;
}

int Recipe::getLikes() const { return likes; }
void Recipe::addLike() { likes++; }

string Recipe::getOwner() const { return owner; }
void Recipe::setOwner(string newOwner) { owner = newOwner; }

Recipe Recipe::fromCSV(string line)
{
    vector<string> cols = split(line, ',');
    if (cols.size() < 3)
        return Recipe();

    string name = cols[0];
    string ingStr = cols[1];
    string stepStr = cols[2];

    if (stepStr.size() > 0 && stepStr[stepStr.size() - 1] == '\r')
        stepStr = stepStr.substr(0, stepStr.size() - 1);

    vector<pair<string, int>> ordered;
    map<string, int> ingMap;

    vector<string> items = split(ingStr, ';');

    for (string item : items)
    {
        vector<string> p = split(item, ':');
        if (p.size() != 2)
            return Recipe();
        if (p[0] == "" || p[1] == "")
            return Recipe();

        bool ok = true;
        for (char c : p[1])
        {
            if (c < '0' || c > '9')
                ok = false;
        }
        if (!ok)
            return Recipe();

        int amount = stoi(p[1]);
        if (amount <= 0)
            return Recipe();

        ordered.push_back({p[0], amount});
        ingMap[p[0]] = amount;
    }

    vector<string> steps = split(stepStr, ';');
    return Recipe(name, ingMap, ordered, steps);
}
