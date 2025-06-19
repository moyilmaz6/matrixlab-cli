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

    // user commands
    if (input_str.rfind("print", 0) == 0)
    {
        std::string var = input_str.substr(6);
        ST.print(var, out); //update function to take oss
        out << "printed: " + var << "\n";
    }
    else if (input_str.rfind("remove", 0) == 0)
    {
        std::string var = input_str.substr(7);
        ST.remove(var);
        out << "removed: " + var << "\n";
    }
    // intercom
    else if (input_str.starts_with("/"))
    {
        if (input_str == "/getTable")
        {
            ST.getUser().toFile(out);
        }
        else if (input_str == "/loadTable")
        {
            ST.clear();
            discardFirstLine(input_str);
            std::istringstream iss(input_str);
            ST.fromFile(iss);
        }
        else if (input_str == "/clearTable")
        {
            ST.clear();
            out << "table cleared" << "\n";
        }
        else if (input_str == "/dumpTable")
        {
            ST.getUser().dump(out);
            out << "table dumped" << "\n";
        }
        else if (input_str == "/list")
        {
            ST.getUser().list(out);
            out << "table listed" << "\n";
        }
    }
    // send it to the interpreter
    else
    {
        try
        {
            run(input_str, ST, keywords, true, out); //updated function to take oss
        }
        catch (const std::exception& e)
        {
            out << "Error: " << e.what() << "\n";
        }
    }
    return out.str();
}
