#include "Vektor.hpp"

// Constructors
Vektor::Vektor()
{
    this->id = "default";
    this->vektor = std::vector<float>();
}

Vektor::Vektor(const std::string& id)
{
    this->id = id;
    this->vektor = std::vector<float>();
}

Vektor::Vektor(const std::string& id, int size)
{
    this->id = id;
    this->vektor = std::vector(size, 0.0f);
}

Vektor::Vektor(const std::string& id, const std::vector<float>& vektor)
{
    this->id = id;
    this->vektor = vektor;
}

// Accessors
std::string Vektor::getId() const
{
    return this->id;
}

void Vektor::setId(const std::string& newId)
{
    this->id = newId;
}

std::vector<float> Vektor::getVektor() const
{
    return this->vektor;
}

void Vektor::setVektor(const std::vector<float>& newVektor)
{
    this->vektor = newVektor;
}

int Vektor::size() const
{
    return static_cast<int>(this->vektor.size());
}

float& Vektor::operator[](int index)
{
    return this->vektor[index];
}

float Vektor::operator[](int index) const
{
    return this->vektor[index];
}

// Iterators
std::vector<float>::iterator Vektor::begin()
{
    return this->vektor.begin();
}

std::vector<float>::iterator Vektor::end()
{
    return this->vektor.end();
}

std::vector<float>::const_iterator Vektor::begin() const
{
    return this->vektor.begin();
}

std::vector<float>::const_iterator Vektor::end() const
{
    return this->vektor.end();
}

// Operations
float Vektor::dot(const Vektor& other) const
{
    if (this->size() != other.size())
    {
        throw std::domain_error("Vector sizes must match!");
    }
    float sum = 0.0f;
    for (int i = 0; i < this->size(); ++i)
    {
        sum += (*this)[i] * other.vektor[i];
    }
    return sum;
}

Vektor Vektor::cross(const Vektor& other) const
{
    if (this->size() != 3 || other.size() != 3)
    {
        throw std::domain_error("Cross product is only defined for 3-dimensional vectors!");
    }
    float x = (*this)[1] * other[2] - (*this)[2] * other[1];
    float y = (*this)[2] * other[0] - (*this)[0] * other[2];
    float z = (*this)[0] * other[1] - (*this)[1] * other[0];

    return Vektor(this->id + "x" + other.id, {x, y, z});
}

float Vektor::magnitude() const
{
    float sum = 0.0f;
    for (int i = 0; i < this->size(); i++)
    {
        sum += std::pow((*this)[i], 2);
    }
    return std::sqrt(sum);
}

Vektor Vektor::normalize() const
{
    Vektor normalVektor(this->id + "_norm", this->vektor);
    float mag = normalVektor.magnitude();
    normalVektor = normalVektor / mag;
    return normalVektor;
}

// Arithmetic
Vektor Vektor::operator+(const Vektor& other) const
{
    Vektor sumVek(this->id + "+" + other.id);
    for (int i = 0; i < this->size(); i++)
    {
        sumVek.vektor.push_back((*this)[i] + other.vektor[i]);
    }
    return sumVek;
}

Vektor Vektor::operator-(const Vektor& other) const
{
    Vektor resVek(this->id + "-" + other.id);
    for (int i = 0; i < this->size(); i++)
    {
        resVek.vektor.push_back((*this)[i] - other.vektor[i]);
    }
    return resVek;
}

Vektor Vektor::operator*(float scalar) const
{
    Vektor resVek(std::to_string(scalar) + this->id);
    for (float i : *this)
    {
        resVek.vektor.push_back(i * scalar);
    }
    return resVek;
}

Vektor Vektor::operator/(float scalar) const
{
    Vektor resVek(this->id + "/" + std::to_string(scalar));
    for (int i = 0; i < this->size(); i++)
    {
        resVek.vektor.push_back((*this)[i] / scalar);
    }
    return resVek;
}

Vektor Vektor::operator-() const
{
    Vektor neg = (*this) * -1.0f;
    neg.setId("-" + this->id);
    return neg;
}

// Utility
void Vektor::print(std::ostream& out) const
{
    out << "Vektor: " << this->id << std::endl;
    for (float element : this->getVektor())
    {
        if (std::fabs(element) < 1e-6)
        {
            element = 0.0f;
        }
        out << static_cast<double>(element) << " ";
    }
    out << std::endl;
}

Vektor Vektor::fromString(const std::string& id, const std::string& str)
{
    Vektor vek(id);
    std::stringstream numStream(str);
    float num;
    std::vector<float> row;
    while (numStream >> num)
    {
        row.push_back(num);
    }
    if (!row.empty())
    {
        vek.vektor = row;
    }
    return vek;
}

std::string Vektor::toString() const
{
    std::string str;
    std::string name = this->id;
    std::string vek;
    for (int i = 0; i < this->size(); i++)
    {
        vek += (std::to_string((*this)[i]) + " ");
    }
    // if (!vek.empty() && vek.back() == ' ')
    // {
    //     vek.pop_back();
    // }
    vek.pop_back();
    //vek += ";";
    return name + " " + vek;
}

bool Vektor::operator==(const Vektor& other) const
{
    if (this->size() != other.size())
    {
        return false;
    }
    for (int i = 0; i < this->size(); i++)
    {
        if ((*this)[i] != other.vektor[i])
        {
            return false;
        }
    }
    return true;
}

//std::ostream& operator<<(std::ostream& os, const Vektor& vektor) {}
