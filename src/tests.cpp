#include "tests.hpp"

void runTests(SymbolTable& ST, const std::unordered_set<std::string>& keywords)
{
    ST.syncUser("Istanbul", 34.f);
    ST.syncUser("Oguz", Matrix("Oguz", {{6, 15, 37}}));
    ST.syncUser("Dasha", Vektor("Dasha", {1, 2, 3, 4, 5, 6, 7, 8, 9}));

    std::stringstream ss("");
    // currently f => variable (float) // 4 OP Test
    ss << "f x = 5" << '\n';
    ss << "f y = 10" << '\n';
    ss << "sum = x + y" << '\n';
    ss << "sub = x - y" << '\n';
    ss << "mult = x * y" << '\n';
    ss << "div = x / y" << '\n';
    ss << "neg = -x" << '\n';

    // currently v => vector // 4 OP Test
    ss << "v vek1 = 1 2 3;" << '\n';
    ss << "v vek2 = 4 5 6;" << '\n';
    ss << "vekSum = vek1 + vek2" << '\n';
    ss << "vekSubs = vek1 - vek2" << '\n';
    ss << "vekMult = vek1 * 2" << '\n';
    ss << "vekDiv = vek2 / 2" << '\n';
    ss << "vekNeg = -vek1" << '\n';

    // Vector functions test
    ss << "mag = mag(vek1)" << '\n';
    ss << "norm = norm(vek1)" << '\n';
    ss << "dot = dot(vek1, vek2)" << '\n';
    ss << "cross = cross(vek1, vek2)" << '\n';
    // Vector projections are not added yet
    // ss << "DC = dot(vek1, vek2) * cross(vek1, vek2)" << '\n'; // works


    // currently m => matrix // 4 OP Test
    ss << "m mat1 = 1 2 3; 2 2 2; 7 8 9;" << '\n';
    ss << "m mat2 = 1 1 1; 2 2 2; 3 3 3;" << '\n';
    ss << "m mat3 = 1 0 0; 0 2 0; 0 0 3;" << '\n';
    ss << "matSum = mat1 + mat2" << '\n';
    ss << "matSubs = mat1 - mat2" << '\n';
    ss << "matMult = mat1 * mat2" << '\n';
    ss << "matDiv = mat1 / mat3" << '\n';
    ss << "matScalarMult = mat1 * 2" << '\n';
    ss << "matScalarDiv = mat2 / 2" << '\n';
    ss << "matNeg = -mat1" << '\n';

    // Matrix functions test
    ss << "det = det(mat3)" << '\n';
    ss << "inv = inv(mat3)" << '\n';
    ss << "transpose = transpose(mat3)" << '\n';
    ss << "trace = trace(mat3)" << '\n';
    ss << "cofactor = cofactor(mat3)" << '\n';
    ss << "rref = rref(mat3)" << '\n';
    ss << "identity = identity(mat3)" << '\n';
    // Reshape, QR, SVD not implemented yet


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
    std::stringstream oss;
    std::string line;
    ST.getUser().dump(oss);
    int counter = 0;
    while(std::getline(oss, line, '\n'))
    {
        counter++;
    }
    ST.getUser().dump();
    // ST.dump();
    std::cout << counter << std::endl;
}
