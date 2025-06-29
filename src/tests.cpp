#include "tests.hpp"

void runTests(SymbolTable& ST, const std::unordered_set<std::string>& keywords)
{
    ST.syncUser("Istanbul", 34.f);
    ST.syncUser("Oguz", Matrix("Oguz", {{6, 15, 37}}));
    ST.syncUser("Dasha", Vektor("Dasha", {1, 2, 3, 4, 5, 6, 7, 8, 9}));

    std::stringstream ss("");
    // currently f => variable (float)
    ss << "f x = 5" << '\n';
    ss << "f y = 10" << '\n';
    ss << "f sum = x + y" << '\n';
    ss << "f sub = x - y" << '\n';
    ss << "f mult = x * y" << '\n';
    ss << "f div = x / y" << '\n';
    ss << "f neg = -x" << '\n';

    // currently v => vector
    ss << "v vek1 = 1 2 3;" << '\n';
    ss << "v vek2 = 4 5 6;" << '\n';
    ss << "v vekSum = vek1 + vek2;" << '\n';
    ss << "v vekSubs = vek1 - vek2;" << '\n';
    ss << "v vekMult = vek1 * 2;" << '\n';
    ss << "v vekDiv = vek2 / 2;" << '\n';
    ss << "v vekNeg = -vek1;" << '\n';

    std::string input_str;
    while(getline(ss, input_str, '\n'))
    {
        try
        {
            run(input_str, ST, keywords, true);
            std::cout << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    ST.getUser().dump();
}
