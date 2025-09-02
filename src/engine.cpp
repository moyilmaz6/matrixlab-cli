//
// Created by Mehmet Oguz Yilmaz on 8/30/25.
//

#include "../include/engine.hpp"

//use a stream instead of "cin/cout"
std::string engine(const std::string& input)
{
    static SymbolTable ST;
    static SymbolTable user;
    ST.setUser(&user);
    // TODO: Add more keywords from all defined functions
    static std::unordered_set<std::string> keywords = {"det", "inv", "transpose", "trace",
        "cofactor", "rref", "identity", "mag", "norm", "dot", "cross"};

    static std::mutex engine_mutex;
    std::lock_guard<std::mutex> lock(engine_mutex);

    std::ostringstream out;
    std::string input_str = input;

    // user commands
    if (input_str.rfind("print", 0) == 0)
    {
        std::string var = input_str.substr(6);
        ST.getUser().print(var, out); //updated function to take oss
        out << "printed: " + var << "\n";
    }
    else if (input_str.rfind("remove", 0) == 0)
    {
        if (input_str.size() < 7)
        {
            out << "please type in what to remove after the keyword" << "\n";
            return out.str();
        }
        std::string var = input_str.substr(7);
        if (!var.empty())
        {
            if (ST.contains(var))
            {
                ST.remove(var);
                out << "removed: " + var << "\n";
            }
        }
        else
        {
            out << "please type in what to remove after the keyword" << "\n";
            return out.str();
        }
    }
    // JNI intercom
    else if (input_str.starts_with("/"))
    {
        if (input_str == "/getTable")
        {
            ST.getUser().toFile(out);
        }
        else if (input_str.starts_with("/loadTable"))
        {
            ST.clear();
            std::string cleanedString = discardFirstLine(input_str);
            std::istringstream iss(cleanedString);
            ST.fromFile(iss);
            out << "table loaded" << "\n";
            //out << input_str << "\n"; // mirror to debug
            //return input_str;
        }
        else if (input_str == "/clearTable")
        {
            ST.clear();
            out << "table cleared" << "\n";
        }
        else if (input_str == "/dumpTable")
        {
            ST.dump(out);
            out << "table dumped" << "\n";
        }
        else if (input_str == "/list")
        {
            ST.getUser().list(out);
            out << "";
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