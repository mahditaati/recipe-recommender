#ifndef INGREDIENT_HPP
#define INGREDIENT_HPP

#include <string>

class Ingredient
{
public:
    Ingredient();
    Ingredient(std::string name, std::string category, int price);

    std::string getName() const;
    std::string getCategory() const;
    int getPrice() const;

    int getCaloriesPerUnit() const;
    int getTotalCalories(int amount) const;

private:
    std::string name;
    std::string category;
    int price;
};

#endif
