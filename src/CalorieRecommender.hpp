#ifndef CALORIE_RECOMMENDER_HPP
#define CALORIE_RECOMMENDER_HPP

#include "Recommender.hpp"

// Lowest total calories first.
class CalorieRecommender : public Recommender
{
public:
    CalorieRecommender();

    std::vector<Recipe> recommend(const std::vector<Recipe> &recipes,
                                  const std::map<std::string, Ingredient> &ingredients,
                                  const std::map<std::string, int> &fridge) const override;
};

#endif
