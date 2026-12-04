#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>
using namespace std;

const string EmptyString = "";

const string CategoryVegetables = "Vegetables";
const string CategoryFruits = "Fruits";
const string CategoryProtein = "Protein";
const string CategoryDairy = "Dairy";
const string CategoryCarbohydratesAndGrains = "Grains and Carbohydrates";
const string CategorySpices = "Spices";
const string CategoryFatsAndOils = "Fats and Oils";

const string PermissionDenied = "Permission Denied";
const string NotFound = "Not Found";
const string BadRequest = "Bad Request";
const string OK = "OK";
const string AlreadyExists = "Already Exists";

const string RoleKey = "role";
const string UsernameKey = "username";
const string PasswordKey = "password";
const string NameKey = "name";
const string AmountKey = "amount";
const string TitleKey = "title";
const string IngredientsKey = "ingredients";
const string StepsKey = "steps";
const string TypeKey = "type";

const string POST = "POST";
const string PUT = "PUT";
const string GET = "GET";
const string DELETE = "DELETE";

const string ChefLower = "chef";
const string VisitorLower = "visitor";
const string Chef = "Chef";
const string Visitor = "Visitor";

const string DoubleQuoteStr = "\"";

const string RecommendersHeader = "recommenders:\n";
const string RecommenderMatchLine = "1. Match based recommender\n";
const string RecommenderCostLine = "2. Cost based recommender\n";
const string RecommenderCalorieLine = "3. Calorie based recommender";

const string MatchBasedRecommender = "Match based recommender";
const string CostBasedRecommender = "Cost based recommender";
const string CalorieBasedRecommender = "Calorie based recommender";

const string RecipeNameSignup = "signup";
const string RecipeNameLogin = "login";
const string RecipeNameLogout = "logout";
const string RecipeNameRecipe = "recipe";
const string RecipeNameIngredient = "ingredient";
const string RecipeNameRecommenders = "recommenders";
const string RecipeNameRecommendations = "recommendations";
const string RecipeNameReport = "report";

const string ColonSpaceNewline = ": \n";
const string IngredientsLabel = "Ingredients: ";
const string CommaSpace = ", ";
const string SpaceNewline = " \n";
const string CaloriesLabel = "Calories: ";
const string StepsLabel = "Steps:\n";
const string Newline = "\n";

const string RefrigeratorEmptyMessage = "No item exists in the refrigerator.";
const string RefrigeratorInventoryPrefix = "Refrigerator inventory for user ";
const string RefrigeratorInventorySuffix = ":\n";

const string RefrigeratorStatusType = "refrigerator_status";
const string RecipeNameLike = "like";
const string RecipeKey = "recipe";
const string RecommenderMostLikedLine = "4. Most-liked based recommender";
const string MostLikedBasedRecommender = "Most-liked base recommender";
const string RecipeNameAddRecommender = "add_recommender";
const string RecipeNameSuggestion = "suggestion";
const string AddIngredientAction = "add_ingredient";
const string IngredientKey = "ingredient";
const string ModifyIngredientAction = "modify_ingredient";
const string MostLikedReportType = "most_liked";
const string CountKey = "count";
const string ChefNoRecipeMessage = "This chef has no recipe.";
const string LikesSuffix = " likes";
const string DotSpace = ". ";

const int DefaultIntValue = 0;
const int CaloriesVegetables = 25;
const int CaloriesFruits = 50;
const int CaloriesProtein = 250;
const int CaloriesDairy = 150;
const int CaloriesCarbohydratesAndGrains = 100;
const int CaloriesSpices = 5;
const int CaloriesFatsAndOils = 120;

const int One = 1;
const int Two = 2;
const int Three = 3;

const int MaxRecommendations = 3;

const int HugeCost = 1000000000;

#endif
