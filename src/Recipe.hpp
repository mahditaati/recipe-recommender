#ifndef RECIPE_HPP
#define RECIPE_HPP

#include <string>
#include <vector>
#include <map>

using namespace std;

class Recipe
{
public:
    Recipe();
    Recipe(string name, map<string, int> ingredients, vector<pair<string, int>> ordered, vector<string> steps);

    string getName() const;
    map<string, int> getIngredients() const;
    vector<pair<string, int>> getIngredientsOrdered() const;
    vector<string> getSteps() const;

    int getLikes() const;
    void addLike();

    static Recipe fromCSV(string line);
    string getOwner() const;
    void setOwner(string owner);

private:
    string name;
    map<string, int> ingredients;
    vector<pair<string, int>> ingredientsOrdered;
    vector<string> steps;
    int likes;
    string owner;
};

#endif
