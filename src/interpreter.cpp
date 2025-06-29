#include "interpreter.hpp"

Interpreter::Interpreter(std::string& str, SymbolTable& ST)
{
    SymbolTable st = ST;
    this->expr = str;
}

std::string Interpreter::generateTempVar()
{
    static int temp_id = 0;
    return "_t" + std::to_string(temp_id++);
}

std::string Interpreter::evaluateFunction(const std::string& func, const std::string& val, SymbolTable& ST)
{
    if (val.find(',') != std::string::npos) // check the number of inputs
    {
        Value obj;
        Value obj2;

        std::stringstream ss(val);
        std::string token;
        std::vector<std::string> vect;
        while (std::getline(ss, token, ','))
        {
            vect.push_back(token);
        }
        //vect[0].pop_back(); // remove the last comma of the first parameter
        vect[1].erase(0, 1); // remove the first space of the second parameter
        if (vect.size() != 2)
        {
            throw std::runtime_error("Invalid function input: " + val);
        }

        std::vector<Value*> results = {&obj, &obj2};

        for (size_t i = 0; i < 2; ++i)
        {
            const std::string& in = vect[i];
            auto it = ST.getTable().find(in);
            if (it == ST.getTable().end())
            {
                Value temp = eval(in, ST.getTable());
                std::string tempName = generateTempVar();
                ST[tempName] = temp;
                *(results[i]) = temp;
            }
            else
            {
                *(results[i]) = it->second;
            }
        }
        if (Vektor* vek = toVektor(obj)) // the first parameter is a vector
        {
            if (Vektor* vek2 = toVektor(obj2)) // the second parameter is a vector
            {
                if (func == "dot")
                {
                    float result = vek->dot(*vek2);
                    std::string id = generateTempVar();
                    ST[id] = result;
                    return id;
                }
                else if (func == "cross")
                {
                    Vektor cross = vek->cross(*vek2);
                    std::string id = generateTempVar();
                    ST[id] = cross;
                    return id;
                }
                throw std::runtime_error("Unknown vector-vector function: " + func);
            }
            throw std::runtime_error("Invalid function input: " + val);
        }
        throw std::runtime_error("Interpreter error with " + func + " and " + val + " input");
    }
    else
    {
        Value obj;
        auto it = ST.getTable().find(val);
        if (it == ST.getTable().end())
        {
            // Evaluate the expression since it's not a known variable
            obj = eval(val, ST.getTable());

            // Store it under a temp variable name
            std::string tempName = generateTempVar();
            ST[tempName] = obj;
            //val = tempName; // syncUser val to point to the stored variable
        }
        else
        {
            obj = it->second;
        }

        if (Matrix* mat = toMatrix(obj)) // matrix functions
        {
            if (func == "det")
            {
                float result = mat->det();
                std::string id = generateTempVar();
                ST[id] = result;
                return id;
            }
            else if (func == "inv")
            {
                Matrix inv = mat->inverse();
                std::string id = generateTempVar();
                ST[id] = inv;
                return id;
            }
            else if (func == "transpose")
            {
                Matrix tr = mat->transpose();
                std::string id = generateTempVar();
                ST[id] = tr;
                return id;
            }
            else if (func == "trace")
            {
                float result = mat->trace();
                std::string id = generateTempVar();
                ST[id] = result;
                return id;
            }
            else if (func == "cofactor")
            {
                Matrix cof = mat->cofactor();
                std::string id = generateTempVar();
                ST[id] = cof;
                return id;
            }
            else if (func == "rref")
            {
                Matrix rref = mat->rref();
                std::string id = generateTempVar();
                ST[id] = rref;
                return id;
            }
            else if (func == "identity")
            {
                Matrix identity = mat->identity();
                std::string id = generateTempVar();
                ST[id] = identity;
                return id;
            }
            else if (func == "copy")
            {
                Matrix copy = mat->copy();
                std::string id = generateTempVar();
                ST[id] = copy;
                return id;
            }
            else
            {
                throw std::runtime_error("Unknown matrix function: " + func);
            }
        }
        else if (Vektor* vek = toVektor(obj)) // vector functions
        {
            if (func == "mag")
            {
                float mag = vek->magnitude();
                std::string id = generateTempVar();
                ST[id] = mag;
                return id;
            }
            else if (func == "norm")
            {
                Vektor norm = vek->normalize();
                std::string id = generateTempVar();
                ST[id] = norm;
                return id;
            }
            else
            {
                throw std::runtime_error("Unknown vector function: " + func + "with the parameters: " + val);
            }
        }
        else
        {
            throw std::runtime_error("Interpreter error with " + func + " and " + val + " input");
        }
    }
}

std::string Interpreter::interpret(std::string& str, SymbolTable& ST,
                                   const std::unordered_set<std::string>& keywords)
{
    if (str.empty())
    {
        throw std::runtime_error("Empty string");
    }
    // std::cout << "Evaluating expression: [" << str << "]" << std::endl;

    if (ST.contains(str))
    {
        return str;
    }

    if (!containsFunc(str))
    {
        if (str.find(',') != std::string::npos) // TODO: Risky line
        {
            return str;
        }
        Value result = eval(str, ST.getTable());
        std::string id = generateTempVar();
        ST[id] = result;
        return id;
    }

    Decoder decoder;
    std::vector<Functions> functions = decoder.decode(str, keywords);
    if (functions.empty())
    {
        throw std::runtime_error("Function detected but none decoded.");
    }

    const auto& function = functions[0];
    const std::string& functionName = function.name;
    std::string argumentExpression = function.arg_expr;

    std::cout << "Parsing function: " << functionName << " with arguments: " << argumentExpression << std::endl;

    std::string evaluatedArgument = interpret(argumentExpression, ST, keywords);
    std::string evaluatedResult = evaluateFunction(functionName, evaluatedArgument, ST);

    // Ensure result is safely wrapped
    str.replace(function.startPos, function.endPos - function.startPos + 1, "(" + evaluatedResult + ")");

    return interpret(str, ST, keywords);
}

// Helper function to convert string to hash for switch statement
// Correct constexpr hash function for const char*
constexpr size_t Interpreter::hashFunctionName(const char* str)
{
    size_t hash = 0;
    while (*str)
    {
        hash = hash * 131 + static_cast<unsigned char>(*str); // cast optional
        ++str;
    }
    return hash;
}

bool Interpreter::isArithmeticExpression(const std::string& expr)
{
    // Check whether the expression contains arithmetic operators
    return (expr.find('+') != std::string::npos ||
        expr.find('-') != std::string::npos ||
        expr.find('*') != std::string::npos ||
        expr.find('/') != std::string::npos);
}

// rewrite using the code from Interpreter::decode()
bool Interpreter::containsFunc(const std::string& expr)
{
    std::regex func_pattern(R"(\b[a-zA-Z_][a-zA-Z0-9_]*\s*\()");
    return std::regex_search(expr, func_pattern);
}

// Helper method to evaluate function arguments (extracted from interpret)
std::string Interpreter::evaluateArgument(std::string& argExpr, SymbolTable& ST,
                                          const std::unordered_set<std::string>& keywords)
{
    if (!containsFunc(argExpr))
    {
        // Directly evaluate arithmetic expressions without nested functions
        Value result = eval(argExpr, ST.getTable());
        std::string evaluatedArg = getName(result);
        ST[evaluatedArg] = result;
        return evaluatedArg;
    }
    else
    {
        // Recursively interpret expressions with nested functions
        return interpret(argExpr, ST, keywords);
    }
}

void Interpreter::splitString()
{
    std::stringstream ss(this->expr);
    std::string token;

    if (std::getline(ss, this->left, '=') && std::getline(ss, this->right))
    {
        // Optional: trim whitespace from left/right if needed
    }
    else
    {
        throw std::runtime_error("Invalid expression: '=' not found or malformed input");
    }
}

// Utility wrapper
Value solve(std::string& str, SymbolTable& ST, std::unordered_set<std::string> keywords)
{
    Interpreter obj(str, ST);
    obj.splitString();
    std::string temp = obj.left;
    std::string name;

    std::istringstream iss(temp);
    std::vector<std::string> words;
    std::string word;

    while (iss >> word)
    {
        words.push_back(word);
    }

    if (words.size() == 2)
    {
        name = words[1];
        // std::cout << "Case 1: creating " << words[0] << '\n';
        if (words[0] == "f")
        {
            Value f = std::stof(obj.right);
            std::cout << "Storing under key: '" << name << "'\n";
            //ST[name] = f;
            ST.syncUser(name, f);
            return f;
        }
        if (words[0] == "v")
        {
            Value v = Vektor::fromString(words[1], obj.right); // redesign fromString()
            std::cout << "Storing under key: '" << name << "'\n";
            //ST[name] = v;
            ST.syncUser(name, v);
            return v;
        }
        if (words[0] == "m")
        {
            Value m = Matrix::fromString(words[1], obj.right); // redesign fromString()
            std::cout << "Storing under key: '" << name << "'\n";
            //ST[name] = m;
            ST.syncUser(name, m);
            return m;
        }
        else throw std::invalid_argument("Undefined type!");
    }
    else
    {
        name = words[0];
        // std::cout << "Case 2: Evaluate and Assign\n";
        std::string modified = obj.interpret(obj.right, ST, keywords);
        Value result = eval(modified, ST.getTable());
        // std::cout << "Eval successful\n";

        std::string id;
        std::visit([&](auto& object)
        {
            using T = std::decay_t<decltype(object)>;
            if constexpr (std::is_same_v<T, float>)
            {
                id = std::to_string(object);
            }
            else if constexpr (std::is_same_v<T, Matrix> || std::is_same_v<T, Vektor>)
            {
                object.setId(name);
                id = object.getId();
            }
            else
            {
                throw std::runtime_error("Unsupported type");
            }
        }, result);
        std::cout << "Storing under key: '" << name << "'\n";

        //ST[name] = result;  // stored under user-defined name
        ST.syncUser(name, result);
        return result;
    }
}
