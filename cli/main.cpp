#include "main.hpp"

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
        else if (input_str == "dump user")
        {
            ST.getUser().dump();
            continue;
        }
        else if (input_str == "dump global")
        {
            ST.dump();
        }
        else if (input_str == "list")
        {
            ST.getUser().list();
            continue;
        }
        else if (input_str.rfind("print", 0) == 0)
        {
            std::string var = input_str.substr(6);
            ST.getUser().print(var);
            std::cout << "printed: " + var << std::endl;
        }
        else if (input_str.rfind("remove", 0) == 0)
        {
            if (input_str.size() < 7)
            {
                std::cout << "please type in what to remove after the keyword" << std::endl;
                continue;
            }
            std::string var = input_str.substr(7);
            if (!var.empty())
            {
                if (ST.contains(var))
                {
                    ST.remove(var);
                    std::cout << "removed: " + var << std::endl;
                }
            }
        }
        else if (input_str == "help")
        {
            std::cout << "Commands: exit, clear, list, dumb <user/global>, print <obj>, remove <obj>, functions, help, tests" << std::endl;
            continue;
        }
        else if (input_str == "functions")
        {
            std::cout << "Functions: " << std::endl;
            continue;
        }
        else if (input_str == "tests")
        {
            std::cout << "Tests: " << std::endl;
            runTests(ST, keywords);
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
        "cofactor", "rref", "identity", "copy", "dot", "cross", "mag", "norm"};

    // runTests(global, keywords);
    program(global, keywords);

    return 0;
}