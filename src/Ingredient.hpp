#ifndef INGREDIENT_HPP
#define INGREDIENT_HPP

#include <string>
using namespace std;

class Ingredient {
public:
    Ingredient();
    Ingredient(string name, string category, int price);

    string getName() const;
    string getCategory() const;
    int getPrice() const;

    int getCaloriesPerUnit() const;
    int getTotalCalories(int amount) const;

private:
    string name;
    string category;
    int price;
};

#endif
