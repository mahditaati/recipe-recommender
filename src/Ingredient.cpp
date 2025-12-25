#include "Ingredient.hpp"
#include "constants.hpp"

Ingredient::Ingredient()
{
    name = EmptyString;
    category = EmptyString;
    price = DefaultIntValue;
}

Ingredient::Ingredient(string name, string category, int price)
{
    this->name = name;
    this->category = category;
    this->price = price;
}

string Ingredient::getName() const { return name; }
string Ingredient::getCategory() const { return category; }
int Ingredient::getPrice() const { return price; }

int Ingredient::getCaloriesPerUnit() const
{
    if (category == CategoryVegetables)
        return CaloriesVegetables;
    if (category == CategoryFruits)
        return CaloriesFruits;
    if (category == CategoryProtein)
        return CaloriesProtein;
    if (category == CategoryDairy)
        return CaloriesDairy;
    if (category == CategoryCarbohydratesAndGrains)
        return CaloriesCarbohydratesAndGrains;
    if (category == CategorySpices)
        return CaloriesSpices;
    if (category == CategoryFatsAndOils)
        return CaloriesFatsAndOils;
    return DefaultIntValue;
}

int Ingredient::getTotalCalories(int amount) const
{
    return getCaloriesPerUnit() * amount;
}
