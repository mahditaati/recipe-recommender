#ifndef COST_RECOMMENDER_HPP
#define COST_RECOMMENDER_HPP

#include "Recommender.hpp"

class CostRecommender : public Recommender
{
public:
    CostRecommender();

    std::vector<Recipe> recommend(const std::vector<Recipe> &recipes,
                                  const std::map<std::string, Ingredient> &ingredients,
                                  const std::map<std::string, int> &fridge) const override;

private:
    int missingCost(const Recipe &r,
                    const std::map<std::string, Ingredient> &ingredients,
                    const std::map<std::string, int> &fridge) const;
};

#endif
