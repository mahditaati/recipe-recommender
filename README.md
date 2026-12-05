# Recipe Recommender

[![build](https://github.com/mahditaati/recipe-recommender-cpp/actions/workflows/build.yml/badge.svg)](https://github.com/mahditaati/recipe-recommender-cpp/actions/workflows/build.yml)

A command-line recipe app in C++20. Chefs add recipes, visitors add what they have
in their fridge and get recipe suggestions.
It started as the final project of the Advanced Programming course at the University of Tehran (Fall 2025).

## Features

- Sign up, log in and log out as a **chef** or a **visitor**
- Chefs add recipes (ingredients with amounts and step-by-step instructions)
- Every visitor has their own fridge
- Built-in recommenders, each showing the top 3 recipes with their calories:
  - **Match based:** fewest missing ingredients (the amount in the fridge does not matter)
  - **Cost based:** lowest cost to buy the missing amounts
  - **Calorie based:** lowest total calories
  - **Most-liked base:** most liked recipes first
- Custom recommenders: a visitor picks a list of ingredients, and recipes that use more of them come first
- Visitors like recipes and suggest changes to them (add an ingredient or change an amount)
- Reports: fridge inventory for visitors, most liked recipes for chefs
- Error responses: `Bad Request`, `Not Found`, `Permission Denied`, `Already Exists`

Ties are always broken by recipe name in descending order.

## Build and run

Requires `g++` with C++20 and `make`.

```bash
make
./recipe-recommender data/ingredients.csv data/recipes.csv
```

Commands are read from standard input, one per line. Run the tests with:

```bash
make test
```

## Commands

Every command has a method, a name, a `?` and then `key value` arguments in any order.

| Command | Who |
|---|---|
| `POST signup ? role <chef\|visitor> username "<name>" password "<password>"` | logged out |
| `POST login ? username "<name>" password "<password>"` | logged out |
| `POST logout ?` | anyone logged in |
| `POST recipe ? title "<name>" ingredients "<item:amount;...>" steps "<step;...>"` | chef |
| `PUT ingredient ? name "<ingredient>" amount <n>` | visitor |
| `GET recommenders ?` | visitor |
| `GET recommendations ? name "<recommender>"` | visitor |
| `POST add_recommender ? name "<name>" ingredients "<item;...>"` | visitor |
| `POST like ? recipe "<name>"` | visitor |
| `POST suggestion ? add_ingredient recipe "<name>" ingredient "<item>" amount <n>` | visitor |
| `POST suggestion ? modify_ingredient recipe "<name>" ingredient "<item>" amount <n>` | visitor |
| `GET report ? type refrigerator_status` | visitor |
| `GET report ? type most_liked [count <n>]` | chef |

## Example

```text
POST signup ? role visitor username "ali" password "1234"
OK
PUT ingredient ? name "egg" amount 2
OK
PUT ingredient ? name "onion" amount 1
OK
PUT ingredient ? name "salt" amount 1
OK
GET recommendations ? name "Match based recommender"
Match based recommender
Shakshuka:
Ingredients: egg:2, tomato:2, onion:1, olive oil:1, salt:1
Calories: 700
Steps:
Saute the onion in olive oil
Add the tomatoes and cook them down
...
```

## Input files

`ingredients.csv`: `name,category,price`. Calories per unit come from the category:

| Category | kcal |
|---|---|
| Vegetables | 25 |
| Fruits | 50 |
| Protein | 250 |
| Dairy | 150 |
| Grains and Carbohydrates | 100 |
| Spices | 5 |
| Fats and Oils | 120 |

`recipes.csv`: `name,ingredients,steps`, where ingredients look like `egg:2;tomato:1` and steps are separated by `;`.

## Design

- `Parser` turns a line into a `Command` (method, name and arguments).
- `App` checks the request (method, command, permission), runs it and builds the response.
- `Recommender` is an abstract base class. `MatchRecommender`, `CostRecommender`,
  `CalorieRecommender`, `MostLikedRecommender` and `CustomRecommender` each implement `recommend()`.
- `Recipe`, `Ingredient`, `User` and `Suggestion` hold the data.

## Project structure

```text
src/      source code
data/     sample ingredients and recipes
tests/    test inputs and expected outputs (tests/run_tests.sh)
Makefile
```

## License

MIT, see `LICENSE`.
