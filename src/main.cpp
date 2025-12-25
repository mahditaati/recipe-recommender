#include <iostream>
#include <string>
#include "Parser.hpp"
#include "App.hpp"
#include "constants.hpp"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc != 3)
        return 0;

    App app;
    app.loadIngredients(argv[1]);
    app.loadRecipes(argv[2]);

    string line;
    while (getline(cin, line))
    {
        Command cmd;
        if (!Parser::parseLine(line, cmd))
        {
            cout << BadRequest << "\n";
            continue;
        }

        string res = app.handleCommand(cmd);
        cout << res << "\n";
    }

    return 0;
}
