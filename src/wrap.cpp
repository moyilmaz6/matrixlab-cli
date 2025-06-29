#include "wrap.hpp"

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
