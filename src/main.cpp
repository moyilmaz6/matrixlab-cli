#include "main.hpp"
#include "JNIWrap.hpp"

void run(std::string& str, SymbolTable& ST, const std::unordered_set<std::string>& keywords, bool print, std::ostream& out)
{
    Value result = solve(str, ST, keywords);
    // ST[result];

    std::visit([print, &out](auto&& obj)
   {
       if (!print) return;

       using T = std::decay_t<decltype(obj)>;
       if constexpr (std::is_same_v<T, float>)
       {
           out << obj << "\n";
       }
       else
       {
           obj.print(out);
       }
   }, result);
}

void program(SymbolTable& ST, const std::unordered_set<std::string>& keywords)
{

    while (true)
    {
        std::string input_str;
        std::getline(std::cin, input_str);
        if (input_str == "exit")
        {
            break;
        }
        else if (input_str == "clear")
        {
            ST.clear();
            continue;
        }
        else if (input_str == "list")
        {
            ST.getUser().dump();
            continue;
        }
        else if (input_str.rfind("print ", 0) == 0)
        {
            std::string var = input_str.substr(6);
            ST.print(var);
            std::cout << "printed: " + var << std::endl;
        }
        else if (input_str.rfind("remove", 0) == 0)
        {
            std::string var = input_str.substr(7);
            ST.remove(var);
            std::cout << "removed: " + var << std::endl;
        }
        else if (input_str == "help")
        {
            std::cout << "Available commands: exit, clear, list, print, remove, help" << std::endl;
            continue;
        }

        else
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
    }
}

// TODO: Extend the program function to cover all the functions

int main()
{
    SymbolTable global;
    SymbolTable user;
    global.setUser(&user);
    // TODO: Add more keywords from all defined functions
    std::unordered_set<std::string> keywords = {"det", "inv", "transpose", "trace",
        "cofactor", "rref", "identity", "copy"};

    // // // Add some test variables | Old Way
    // global["x"] = 2.0f;
    // global["v1"] = Vektor("v1", {1, 2, 3});
    // global["v2"] = Vektor("v2", {4, 5, 6});
    // global["A"] = Matrix("A", {{1, 2}, {3, 4}});
    // global["B"] = Matrix("B", {{5, 6}, {7, 8}});
    //
    // Matrix mat("ABC", 5, 7);
    // global[mat];
    //
    // float num = 1923.000;
    // global[num];
    //
    // global["Number1"] = 2004.0f;
    // global["Number2"] = 23.0f;

    // Add some test variables | Updated
    global.syncUser("Istanbul", 34.f);
    global.syncUser("Oguz", Matrix("Oguz", {{6, 15, 37}}));
    global.syncUser("Dasha", Vektor("Dasha", {1, 2, 3, 4, 5, 6, 7, 8, 9}));

    program(global, keywords);

    return 0;
}