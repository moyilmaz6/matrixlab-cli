#include "JNIWrap.hpp"

//use a stream instead of "cin/cout"
std::string cppEngine(const std::string& input)
{
    static SymbolTable ST;
    static SymbolTable user;
    ST.setUser(&user);
    // TODO: Add more keywords from all defined functions
    static std::unordered_set<std::string> keywords = {"det", "inv", "transpose", "trace",
        "cofactor", "rref", "identity", "copy"};

    static std::mutex engine_mutex;
    std::lock_guard<std::mutex> lock(engine_mutex);

    std::ostringstream out;
    std::string input_str = input;

    if (input_str == "clear")
    {
        ST.clear();
        out << "memory cleared" << std::endl;
    }
    else if (input_str == "list")
    {
        ST.getUser().dump(out); //update function to take oss
        out << "memory dumped" << std::endl;
    }
    else if (input_str.rfind("print ", 0) == 0)
    {
        std::string var = input_str.substr(6);
        ST.print(var, out); //update function to take oss
        out << "printed: " + var << std::endl;
    }
    else if (input_str.rfind("remove", 0) == 0)
    {
        std::string var = input_str.substr(7);
        ST.remove(var);
        out << "removed: " + var << std::endl;
    }
    else if (input_str == "help")
    {
        out << "Available commands: exit, clear, list, print, remove, help" << std::endl;
    }
    else if (input_str == "SaveToFile")
    {

        out << "Saving..." << std::endl;
    }
    else
    {
        try
        {
            run(input_str, ST, keywords, true, out); //update function to take oss
        }
        catch (const std::exception& e)
        {
            out << "Error: " << e.what() << "\n";
        }
    }
    return out.str();
}
