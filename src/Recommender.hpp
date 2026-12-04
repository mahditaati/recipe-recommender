#ifndef RECOMMENDER_HPP
#define RECOMMENDER_HPP

#include <string>
#include <vector>
#include <map>
#include <functional>
#include "Recipe.hpp"
#include "Ingredient.hpp"

class Recommender
{
public:
    Recommender(std::string name);
    virtual ~Recommender() = default;

    std::string getName() const;

    virtual std::vector<Recipe> recommend(const std::vector<Recipe> &recipes,
                                          const std::map<std::string, Ingredient> &ingredients,
                                          const std::map<std::string, int> &fridge) const = 0;

    static void sortRecipes(std::vector<Recipe> &list, const std::function<int(const Recipe &)> &key);

private:
    std::string name;
};

#endif
