#ifndef RECIPE_HPP
#define RECIPE_HPP

#include <string>
#include <vector>
#include <map>
#include "Ingredient.hpp"

class Recipe
{
public:
    Recipe();
    Recipe(std::string name, std::map<std::string, int> ingredients, std::vector<std::pair<std::string, int>> ordered, std::vector<std::string> steps);

    std::string getName() const;
    std::map<std::string, int> getIngredients() const;
    std::vector<std::pair<std::string, int>> getIngredientsOrdered() const;
    std::vector<std::string> getSteps() const;

    int calculateCalories(const std::map<std::string, Ingredient> &allIngredients) const;

    int getLikes() const;
    void addLike();

    static Recipe fromCSV(std::string line);
    std::string getOwner() const;
    void setOwner(std::string owner);

private:
    std::string name;
    std::map<std::string, int> ingredients;
    std::vector<std::pair<std::string, int>> ingredientsOrdered;
    std::vector<std::string> steps;
    int likes;
    std::string owner;
};

#endif
