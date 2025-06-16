#include "Matrix.hpp"

Matrix::Matrix()
{
    this->id = "default";
    this->matrix = std::vector<std::vector<float>>();
}

Matrix::Matrix(const std::string& id)
{
    this->id = id;
    this->matrix = std::vector<std::vector<float>>();
}

Matrix::Matrix(const std::string& id, int rows, int cols)
{
    this->id = id;
    this->matrix = std::vector<std::vector<float>>(rows, std::vector<float>(cols, 0.0f));
}

Matrix::Matrix(const std::string& id, const std::vector<std::vector<float>>& matrix)
{
    this->id = id;
    this->matrix = matrix;
}

Matrix::Matrix(const std::vector<Vektor>& vektors)
{
    this->id = "FromVektor";
    std::vector<std::vector<float>> mat;
    for (const Vektor& v : vektors)
    {
        mat.push_back(v.getVektor());
    }
    this->matrix = mat;
}

// Accessors
std::string Matrix::getId() const
{
    return this->id;
}

void Matrix::setId(const std::string& newId)
{
    this->id = newId;
}

int Matrix::rows() const
{
    return this->matrix.size();
}

int Matrix::cols() const
{
    return this->matrix[0].size();
}

std::vector<float> Matrix::getRow(int row) const
{
    return this->matrix[row];
}

void Matrix::setRow(int row, std::vector<float> newRow)
{
    this->matrix[row] = newRow;
}

std::vector<float> Matrix::getCol(int col) const
{
    std::vector<float> vec;
    for (const std::vector<float>& row : this->matrix)
    {
        vec.push_back(row[col]);
    }
    return vec;
}

void Matrix::setCol(int col, std::vector<float> newCol)
{
    for (int i = 0; i < this->rows(); i++)
    {
        this->matrix[i][col] = newCol[i];
    }
}

float& Matrix::operator()(int row, int col)
{
    //write
    return this->matrix[row][col];
}

float Matrix::operator()(int row, int col) const
{
    // read
    return this->matrix[row][col];
}

// Row operations
void Matrix::add(int row1, int row2)
{
    std::vector<float> r1 = this->getRow(row1);
    std::vector<float> r2 = this->getRow(row2);
    for (int i = 0; i < this->cols(); i++)
    {
        r1[i] = r1[i] + r2[i];
    }
    this->setRow(row1, r1);
}

void Matrix::multiply(int row, float scalar)
{
    std::vector<float> r = this->getRow(row);
    for (int i = 0; i < this->cols(); i++)
    {
        r[i] = r[i] * scalar;
    }
    this->setRow(row, r);
}

void Matrix::swapRow(int row1, int row2)
{
    std::vector<float> temp = this->getRow(row1);
    this->setRow(row1, this->getRow(row2));
    this->setRow(row2, temp);
}

void Matrix::swapCol(int col1, int col2)
{
    std::vector<float> temp = this->getCol(col1);
    this->setRow(col1, this->getCol(col2));
    this->setRow(col2, temp);
}

// Matrix Operations
Matrix Matrix::transpose() const
{
    Matrix transposeMatrix(this->id + "t", this->cols(), this->rows());
    for (int i = 0; i < this->rows(); i++)
    {
        for (int j = 0; j < this->cols(); j++)
        {
            transposeMatrix(j, i) = (*this)(i, j);
        }
    }
    return transposeMatrix;
}

Matrix Matrix::inverse() const
{
    if (this->matrix.empty())
    {
        throw std::invalid_argument("Empty matrix!");
    }
    if (!this->isSquare())
    {
        throw std::domain_error("Not a square matrix!");
    }
    if (this->det() == 0)
    {
        throw std::invalid_argument("Determinant is 0!");
    }
    if (this->rows() == 2)
    {
        float det = this->det();
        std::vector<std::vector<float>> inv = {
            {(*this)(1, 1), -(*this)(0, 1)},
            {-(*this)(1, 0), (*this)(0, 0)}
        };
        Matrix inverse(this->id + "%", inv);
        inverse = inverse * (1.0f / det);
        return inverse;
    }
    else if (this->rows() > 2)
    {
        float det = this->det();
        Matrix cof = this->cofactor();
        Matrix inverse = cof.transpose();
        return inverse / det;
    }
    throw std::logic_error("Inverse could not be calculated!");
}

float Matrix::det() const
{
    if (this->matrix.empty())
    {
        std::cout << "Matrix is empty" << std::endl;
        return 0;
    }
    if (!this->isSquare())
    {
        std::cout << "Not a square matrix" << std::endl;
        return 0;
    }
    if (this->rows() < 3)
    {
        return this->cross();
    }
    else
    {
        float determinant = 0.0f;
        for (int x = 0; x < this->cols(); x++)
        {
            Matrix submatrix = this->getMinor(0, x);
            int sign = (x % 2 == 0) ? 1 : -1;
            determinant += sign * (*this)(0, x) * submatrix.det();
        }
        return determinant;
    }
}

float Matrix::trace() const
{
    if (!this->isSquare())
    {
        std::cout << "Not a square matrix" << std::endl;
        return 0;
    }
    float sum = 0.0f;
    for (int i = 0; i < this->rows(); i++)
    {
        sum += (*this)(i, i);
    }
    return sum;
}

Matrix Matrix::cofactor() const
{
    if (this->matrix.empty())
    {
        throw std::invalid_argument("Matrix is empty");
    }
    if (!this->isSquare())
    {
        throw std::domain_error("Not a square matrix!");
    }
    Matrix cof(this->id + "cof", this->rows(), this->cols());
    for (int x = 0; x < this->rows(); x++)
    {
        for (int y = 0; y < this->cols(); y++)
        {
            Matrix submatrix = this->getMinor(x, y);
            int sign = ((x + y) % 2 == 0) ? 1 : -1;
            cof(x, y) = sign * submatrix.det();
        }
    }
    return cof;
}

Matrix Matrix::rref() const
{
    Matrix rref(this->id + "$", this->matrix);
    int end = this->rows();
    int start = 0;

    for (int j = 0; j < this->cols() && start < this->rows(); j++)
    {
        bool pivotFound = false;
        int pivotRow = -1;
        float largest = 0.0f;

        for (int i = start; i < end; i++) // changed
        {
            float val = rref(i, j);
            if (std::fabs(val) > 1e-6)
            {
                if (std::fabs(val - 1.0f) < 1e-6)
                {
                    pivotRow = i;
                    pivotFound = true;
                    break;
                }
                else if (std::fabs(val) > largest)
                {
                    largest = std::fabs(val);
                    pivotRow = i;
                }
            }
        }

        if (pivotRow == -1) continue;
        if (pivotRow != start)
        {
            rref.swapRow(start, pivotRow);
        }

        float pivotVal = rref(start, j);
        for (int k = 0; k < rref.cols(); k++)
        {
            rref(start, k) /= pivotVal;
        }
        for (int i = 0; i < rref.rows(); i++) // changed
        {
            if (i != start)
            {
                float factor = rref(i, j);
                for (int k = 0; k < rref.cols(); k++)
                {
                    rref(i, k) -= factor * rref(start, k);
                }
            }
        }
        start++;
    }
    for (int i = 0; i < rref.rows(); ++i)
    {
        for (int j = 0; j < rref.cols(); ++j)
        {
            if (std::fabs(rref(i, j)) < 1e-6) rref(i, j) = 0.0f;
        }
    }

    return rref;
}

Matrix Matrix::identity() const
{
    if (this->rows() != this->cols())
    {
        throw std::domain_error("Not square");
    }
    return eye(this->rows());
}

Matrix Matrix::copy() const
{
    return Matrix(this->id + "_copy", this->matrix);
}

Matrix Matrix::getMinor(int row, int col) const
{
    // exclude given row and column
    Matrix minor(this->id + "_sub", this->rows() - 1, this->cols() - 1);
    int sub_i = 0;
    for (int i = 0; i < this->rows(); i++)
    {
        int sub_j = 0;
        if (i == row) continue;
        for (int j = 0; j < this->cols(); j++)
        {
            if (j == col) continue;
            minor(sub_i, sub_j++) = (*this)(i, j);
        }
        sub_i++;
    }
    return minor;
}

Matrix Matrix::sub(int r1, int r2, int c1, int c2) const
{
    std::vector<std::vector<float>> mat;
    mat.resize(r2 - r1, std::vector<float>(c2 - c1));
    int row = 0;
    for (int i = r1; i < r2; i++)
    {
        int col = 0;
        for (int j = c1; j < c2; j++)
        {
            mat[row][col] = (*this)(i, j);
            col++;
        }
        row++;
    }
    return Matrix(this->id + "_sub", mat);
}

Matrix Matrix::reShape(int rows, int cols) const { return Matrix(); } // convert to string and call fromString
Matrix Matrix::qr() const { return Matrix(); }
Matrix Matrix::svd() const { return Matrix(); }

// Arithmetic
Matrix Matrix::operator+(const Matrix& other) const
{
    if (this->rows() != other.rows() || this->cols() != other.cols())
    {
        throw std::invalid_argument("Matrix sizes don't match!");
    }
    Matrix sum(this->id + "p" + other.id, this->rows(), this->cols());
    for (int i = 0; i < this->rows(); i++)
    {
        for (int j = 0; j < this->cols(); j++)
        {
            sum(i, j) = (*this)(i, j) + other(i, j);
        }
    }
    return sum;
}

Matrix Matrix::operator-(const Matrix& other) const
{
    if (this->rows() != other.rows() || this->cols() != other.cols())
    {
        throw std::invalid_argument("Matrix sizes don't match!");
    }
    Matrix res(this->id + "s" + other.id, this->rows(), this->cols());
    for (int i = 0; i < this->rows(); i++)
    {
        for (int j = 0; j < this->cols(); j++)
        {
            res(i, j) = (*this)(i, j) - other(i, j);
        }
    }
    return res;
}

Matrix Matrix::operator*(const Matrix& other) const
{
    if (this->cols() != other.rows())
    {
        throw std::domain_error("Rows and columns do not match!");
    }
    else
    {
        Matrix product(this->id + "x" + other.id, this->rows(), other.cols());
        for (int i = 0; i < this->rows(); i++)
        {
            for (int j = 0; j < other.cols(); j++)
            {
                product(i, j) = dot(this->getRow(i), other.getCol(j));
            }
        }
        return product;
    }
}

Matrix Matrix::operator/(const Matrix& other) const
{
    Matrix mat = (*this) * other.inverse();
    Matrix res(this->id + "d" + other.id, mat.matrix);
    return res;
}

Matrix Matrix::operator*(float scalar) const
{
    Matrix res(std::to_string(scalar) + this->id, this->rows(), this->cols());
    for (int i = 0; i < this->rows(); i++)
    {
        for (int j = 0; j < this->cols(); j++)
        {
            res(i, j) = (*this)(i, j) * scalar;
        }
    }
    return res;
}

Matrix operator*(float scalar, const Matrix& matrix)
{
    return matrix * scalar;
}

Matrix Matrix::operator/(float scalar) const
{
    Matrix res(this->id + "d" + std::to_string(scalar), this->rows(), this->cols());
    for (int i = 0; i < this->rows(); i++)
    {
        for (int j = 0; j < this->cols(); j++)
        {
            res(i, j) = (*this)(i, j) / scalar;
        }
    }
    return res;
}

Matrix Matrix::operator-() const
{
    // unary minus
    Matrix neg = (*this) * -1.0f;
    neg.setId("-" + this->id);
    return neg;
}

// Utility
void Matrix::print(std::ostream& out) const
{
    out << "Matrix: " << this->id << std::endl;
    for (const std::vector<float>& v : this->matrix)
    {
        for (float element : v)
        {
            if (fabs(element) < 1e-6)
            {
                element = 0.0f;
            }
            out << static_cast<double>(element) << " ";
        }
        out << std::endl;
    }
}

Matrix Matrix::zeros(int row, int col)
{
    Matrix zeros("zeros", row, col);
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            zeros(i, j) = 0.0f;
        }
    }
    return zeros;
}

Matrix Matrix::ones(int row, int col)
{
    Matrix ones("ones", row, col);
    for (int i = 0; i < row; ++i)
    {
        for (int j = 0; j < col; ++j)
        {
            ones(i, j) = 1.0f;
        }
    }
    return ones;
}

Matrix Matrix::random(int row, int col, int range) {
    Matrix random("eye", row, col);
    for (int i = 0; i < row; ++i) {
        for (int j = 0; j < col; ++j) {
            random(i, j) = static_cast<float>(rand() % range + 1);
        }
    }
    return random;
}

Matrix Matrix::eye(int size)
{
    Matrix eye("eye", size, size);
    for (int i = 0; i < size; ++i)
    {
        for (int j = 0; j < size; ++j)
        {
            if (i == j) eye(i, j) = 1.0f;
            else eye(i, j) = 0.0f;
        }
    }
    return eye;
}

Matrix Matrix::fromString(const std::string& id, const std::string& str)
{
    Matrix mat(id);
    std::vector<std::vector<float>> m;
    std::stringstream ss(str);
    std::string token;
    while (std::getline(ss, token, ','))
    {
        std::stringstream numStream(token);
        float num;
        std::vector<float> row;
        while (numStream >> num)
        {
            row.push_back(num);
        }
        if (!row.empty())
        {
            m.push_back(row);
        }
    }
    mat.matrix = m;
    return mat;
}

Matrix Matrix::fromString(const std::string& id, const std::string& str, int rows, int cols)
{
    Matrix mat(id);
    std::vector<std::vector<float>> m(rows, std::vector<float>(cols));
    std::stringstream ss(str);
    float num;
    std::vector<float> vec;
    while (ss >> num)
    {
        vec.push_back(num);
    }
    int difference = vec.size() - (rows * cols);
    if (difference > 0)
    {
        throw std::invalid_argument(
            "Input does not fit to given dimensions: " + std::to_string(rows) + "x" + std::to_string(cols));
    }
    if (difference < 0)
    {
        for (int i = 0; i < difference; i++)
        {
            vec.push_back(0.0f);
        }
    }
    if (!vec.empty())
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                m[i][j] = vec[i * cols + j];
            }
        }
        mat.matrix = m;
    }
    return mat;
}

std::string Matrix::toString() const
{
    std::string str;
    std::string name = this->id;
    std::string matrix;
    for (int i = 0; i < this->rows(); i++)
    {
        for (int j = 0; j < this->cols(); j++)
        {
            matrix += (std::to_string((*this)(i, j)) + " ");
        }
        // if (!matrix.empty() && matrix.back() == ' ')
        // {
        //     matrix.pop_back();
        // }
        matrix.pop_back();
        //matrix += ";";
    }
    return name + " " + matrix;
}

bool Matrix::isSquare() const
{
    return this->rows() == this->cols();
}

bool Matrix::operator==(const Matrix& other) const
{
    const auto& mat1 = this->matrix;
    const auto& mat2 = other.matrix;

    if (mat1.size() != mat2.size())
    {
        return false;
    }
    if (!mat1.empty() && mat1[0].size() != mat2[0].size())
    {
        return false;
    }
    for (int i = 0; i < mat1.size(); ++i)
    {
        for (int j = 0; j < mat1[i].size(); ++j)
        {
            if (mat1[i][j] != mat2[i][j])
            {
                return false;
            }
        }
    }
    return true;
}

float Matrix::cross() const
{
    if (this->matrix.empty())
    {
        std::cout << "Matrix is empty" << std::endl;
        return 0;
    }
    if (!this->isSquare())
    {
        std::cout << "Not a square matrix" << std::endl << std::endl;
        return 0;
    }
    if (this->rows() == 1)
    {
        return (*this)(0, 0);
    }
    if (this->rows() == 2 && this->cols() == 2)
    {
        float det = (*this)(0, 0) * (*this)(1, 1) - (*this)(0, 1) * (*this)(1, 0);
        if (fabs(det) > 1e-6)
        {
            return det;
        }
        else
        {
            det = 0.0f;
            return det;
        }
    }
    else
    {
        throw std::domain_error("Not 2x2");
    }
}

float Matrix::dot(const std::vector<float>& v1, const std::vector<float>& v2) const
{
    float result = 0;
    for (int i = 0; i < v1.size(); i++)
    {
        result += v1[i] * v2[i];
    }
    return result;
}

//std::ostream& operator<<(std::ostream& os, const Matrix::Matrix& matrix) {}
