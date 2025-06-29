#include "parser.hpp"

void Parser::advance()
{
    current = lexer.next_token();
}

int Parser::lbp()
{
    if (current.type == OPERATOR)
    {
        return binding_power[current.op];
    }
    return 0;
}

Value Parser::nud()
{
    if (current.type == NUMBER)
    {
        float val = current.value;
        advance();
        return val;
    }
    if (current.type == VARIABLE)
    {
        std::string name = current.name;
        advance();
        if (symbols.count(name)) return symbols[name];
        throw std::runtime_error("Undefined variable in parser: " + name);
    }
    if (current.type == LPAREN)
    {
        advance();
        Value val = expression(0);
        if (current.type != RPAREN)
        {
            throw std::runtime_error("Missing ')'");
        }
        advance();
        return val;
    }
    if (current.type == OPERATOR && current.op == '-')
    {
        advance();
        Value val = expression(30);
        return std::visit([](auto&& x) -> Value { return -x; }, val);
    }
    throw std::runtime_error("Unexpected token in nud()");
}

Value Parser::led(Value left)
{
    char op = current.op;
    int bp = binding_power[op];
    advance();
    Value right = expression((op == '^') ? bp - 1 : bp);

    return std::visit([&](auto&& a, auto&& b) -> Value
    {
        using A = std::decay_t<decltype(a)>;
        using B = std::decay_t<decltype(b)>;

        if constexpr (std::is_same_v<A, float> && std::is_same_v<B, float>)
        {
            switch (op)
            {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/': return a / b;
            case '^': return std::pow(a, b);
            }
        }
        if constexpr (std::is_same_v<A, Vektor> && std::is_same_v<B, Vektor>)
        {
            switch (op)
            {
            case '+': return a + b;
            case '-': return a - b;
            }
            throw std::runtime_error("Vector x Vector is not supported! Use dot product!");
        }
        if constexpr (std::is_same_v<A, Matrix> && std::is_same_v<B, Matrix>)
        {
            switch (op)
            {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/': return a / b;
            }
        }
        if constexpr (std::is_same_v<A, float>)
        {
            if (op == '*') return b * a;
            if (op == '/') throw std::runtime_error("Scalar / Matrix is not defined!");
        }
        if constexpr (std::is_same_v<B, float>)
        {
            if (op == '*') return a * b;
            if (op == '/') return a / b;
        }
        throw std::runtime_error("Unsupported token in led()");
    }, left, right);
}

Parser::Parser(const std::string& input, std::unordered_map<std::string, Value>& symbols) : lexer(input),
    symbols(symbols)
{
    binding_power['+'] = 10;
    binding_power['-'] = 10;
    binding_power['*'] = 20;
    binding_power['/'] = 20;
    binding_power['^'] = 30;
    advance();
}

Value Parser::expression(int rbp)
{
    Value left = nud();
    while (rbp < lbp())
    {
        left = led(left);
    }
    return left;
}

Token Parser::get_current_token() const
{
    return current;
}

// Utility parser parse(str, symbols, true) for printing. Printing is closed by default
Value eval(const std::string& str, std::unordered_map<std::string, Value>& symbols, bool print)
{
    Parser parser(str, symbols);
    Value result = parser.expression();

    if (!symbols.contains(parser.get_current_token().name))
    {
        if (parser.get_current_token().type != END)
        {
            throw std::runtime_error("Unexpected token after expression." + parser.get_current_token().name);
        }
    }

    std::visit([print](auto&& obj)
    {
        if (!print) return;

        using T = std::decay_t<decltype(obj)>;
        if constexpr (std::is_same_v<T, float>)
        {
            std::cout << obj << "\n";
        }
        else
        {
            obj.print();
        }
    }, result);

    return result;
}
