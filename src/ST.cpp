#include "ST.hpp"

SymbolTable::SymbolTable() = default;

// this function syncs the global table values to user values if it's not a temporary system file
// Value & SymbolTable::update(const std::string &key, const Value &val) {
//     if (user && !isTempVar(key)) {
//         this->user->update(key, val);
//     }
//     this->symbols[key] = val;
//     return this->symbols[key];
// }


Value &SymbolTable::operator[](const std::string &key) {
    // return update(key, this->symbols[key]); // This initially inserts the key with a null value and calls update()
    return this->symbols[key];
}

Value &SymbolTable::operator[](const Value &val) {
    std::string key;

    std::visit([&key](auto &&obj) {
        if constexpr (std::is_class_v<std::decay_t<decltype(obj)> >) {
            key = obj.getId();
        } else {
            key = std::to_string(obj);
        }
    }, val);

    if (!this->contains(key)) { // insert if not already there
        this->symbols[key] = val;
    }
    //return this->update(key, val);
    return this->symbols[key]; // return a reference if already there
}

void SymbolTable::setUser(SymbolTable *user) {
    this->user = user;
}

SymbolTable& SymbolTable::getUser() const
{
    return *this->user;
}

void SymbolTable::syncUser(const std::string& key, const Value& val)
{
    if (user && !isTempVar(key))
    {
        this->user->symbols[key] = val;
    }
    this->symbols[key] = val;
}

std::unordered_map<std::string, Value> &SymbolTable::getTable() {
    return this->symbols;
}

bool SymbolTable::contains(const std::string &key) const {
    return this->symbols.find(key) != this->symbols.end();
}

// Updated
void SymbolTable::remove(const std::string &key) {
    this->symbols.erase(key);
    if (user) {
        this->user->remove(key);
    }
}

void SymbolTable::print(const std::string &key, std::ostream &out) const {
    if (!this->contains(key)) {
        out << "Undefined variable: " << key << std::endl;
        return;
    }
    std::visit([&out](auto &&obj) {
        if constexpr (std::is_class_v<std::decay_t<decltype(obj)> >) {
            obj.print(out);
        } else {
            out << obj << std::endl;
        }
    }, this->symbols.at(key));
}

// update the temp variable name
bool SymbolTable::isTempVar(const std::string &key) const {
    return key.starts_with("_t");
}

void SymbolTable::clear() {
    this->symbols.clear();
    if (user) {
        this->user->clear();
    }
}

void SymbolTable::dump(std::ostream &out) const {
    for (auto &[key, val]: this->symbols) {
        std::visit([&key, &out](auto &&obj) {
            if constexpr (std::is_class_v<std::decay_t<decltype(obj)> >) {
                out << "obj " << obj.getId() << "\n";
            } else {
                out << "var " << key << "\n";
            }
        }, val);
    }
}

void SymbolTable::list(std::ostream& out) const
{
    for (auto &[key, val]: this->symbols)
    {
        out << key << "\n";
    }
}


// flush outs the table line by line to an output stream to format it for ease of reading
// TODO: mark the object type as either v, m, or f
void SymbolTable::toFile(std::ostream &out) const {
    for (auto &[key, val]: this->symbols) {
        std::visit([&key, &out](auto &&obj) {
            using T = std::decay_t<decltype(obj)>;
            if constexpr (std::is_same_v<T, Matrix>) {
                out << "m " << obj.toString() << "\n"; // toString is in the form of <key> <value>;
            }
            if constexpr (std::is_same_v<T, Vektor>) {
                out << "v " << obj.toString() << "\n";
            }
            if constexpr (std::is_same_v<T, float>) {
                out << "f " << key << " " << std::to_string(obj) << ";\n";
            }
        }, val);
    }
}

// reads from an input stream line by line to create fill the table
void SymbolTable::fromFile(std::istream &in) const {
    std::string line;
    std::string key;
    while (std::getline(in, line)) {
        Value obj = fromString(line); // TODO: implement fromString
        if (std::holds_alternative<Matrix>(obj) ||
            std::holds_alternative<Vektor>(obj)) {
            key = getName(obj);
        }
        else {
            const size_t pos = line.find(' ', 2);
            key = line.substr(2, pos - 2);
        }
        this->getUser().symbols[key] = obj;
    }
}

bool SymbolTable::isMatrix(const std::string &key) const {
    if (!this->contains(key)) return false;
    return std::holds_alternative<Matrix>(this->symbols.at(key));
}

bool SymbolTable::isVektor(const std::string &key) const {
    if (!this->contains(key)) return false;
    return std::holds_alternative<Vektor>(this->symbols.at(key));
}

bool SymbolTable::isNumber(const std::string &key) const {
    if (!this->contains(key)) return false;
    return std::holds_alternative<float>(this->symbols.at(key));
}