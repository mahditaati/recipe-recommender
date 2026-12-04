#ifndef CUSTOM_RECOMMENDER_HPP
#define CUSTOM_RECOMMENDER_HPP

#include "Recommender.hpp"

// Recipes that use the most of the chosen ingredients first;
// recipes that use none of them are left out.
class CustomRecommender : public Recommender
{
public:
    CustomRecommender(std::string name, std::vector<std::string> ingredients);

    std::vector<std::string> getIngredients() const;

    std::vector<Recipe> recommend(const std::vector<Recipe> &recipes,
                                  const std::map<std::string, Ingredient> &ingredients,
                                  const std::map<std::string, int> &fridge) const override;

private:
    std::vector<std::string> ingredients;

    int matchScore(const Recipe &r) const;
};

#endif
