#include "value.hpp"

Matrix* toMatrix(Value& v)
{
    return std::get_if<Matrix>(&v);
}

Vektor* toVektor(Value& v)
{
    return std::get_if<Vektor>(&v);
}

float* toFloat(Value& v)
{
    return std::get_if<float>(&v);
}

// TODO: implement these two functions to complete the toFile and fromFile functions
// std::string toString(Value &v) {
//
//     return std::visit([](auto&& obj)
//     {
//         using T = std::decay_t<decltype(obj)>;
//         if constexpr (std::is_same_v<T, Matrix>)
//         {
//             return obj.toString();
//         }
//         else if constexpr (std::is_same_v<T, Vektor>)
//         {
//             return obj.toString();
//         }
//         else {
//             return std::to_string(obj);
//         }
//     }, v);
// }

Value fromString(std::string &str) {
    std::stringstream ss(str);
    std::string type;
    ss >> type;
    if (type == "m") {
        std::string matrixName;
        ss >> matrixName;
        std::string matrixData;
        std::vector<std::vector<float>> data;
        while (getline(ss, matrixData, ';')) {
            if (matrixData.find_first_not_of(" \t\r\n") != std::string::npos)
            {
            data.push_back(readVector(matrixData));
            }
        }
        return Matrix(matrixName, data);
    }
    if (type == "v") {
        std::string vectorName;
        ss >> vectorName;
        std::string vectorData;
        getline(ss, vectorData, ';');
        const std::vector<float> data = readVector(vectorData);
        return Vektor(vectorName, data);
    }
    if (type == "f") { // it's a float
        std::string variableName;
        ss >> variableName;
        std::string f;
        getline(ss, f, ';');
        return std::stof(f);
    }
    throw std::runtime_error("Invalid string format (fromString)");
}


std::string getName(Value& val)
{
    return std::visit([](auto&& obj)
    {
        using T = std::decay_t<decltype(obj)>;
        if constexpr (std::is_same_v<T, float>)
        {
            return std::to_string(obj);
        }
        else
        {
            return obj.getId();
        }
    }, val);
}
