#ifndef MATCH_RECOMMENDER_HPP
#define MATCH_RECOMMENDER_HPP

#include "Recommender.hpp"

// Fewest missing ingredients first (the amount in the fridge does not matter).
class MatchRecommender : public Recommender
{
public:
    MatchRecommender();

    std::vector<Recipe> recommend(const std::vector<Recipe> &recipes,
                                  const std::map<std::string, Ingredient> &ingredients,
                                  const std::map<std::string, int> &fridge) const override;

private:
    int missingIngredientCount(const Recipe &r, const std::map<std::string, int> &fridge) const;
};

#endif
