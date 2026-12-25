#include "Settings.hpp"

#include "Data/ArrayVariant.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantVector.hpp"
#include "Data/VariantValueType.hpp"

#include <fstream>
#include <string>

namespace {

using Type = Data::VariantValueType;

// Adds one value. A map stores it under its key, a vector at its end.
struct MapWriter {
    Data::TypedVariantMap& map;
    template<class T> void Add(unsigned key, T value) { map.SetVariant(key, value); }
    Data::TypedVariant* AddType(unsigned key, Type type) { return map.CreateVariantType(key, type); }
};
struct VectorWriter {
    Data::TypedVariantVector& vector;
    template<class T> void Add(unsigned, T value) { vector.AddVariant(value); }
    Data::TypedVariant* AddType(unsigned, Type type) { return vector.AddVariantType(type); }
};

// Each line is "key type value". A container's lines end with "}".
template<class Writer>
bool Read(std::istream& file, Writer writer) {
    std::string line;
    while (std::getline(file, line)) {
        if (line == "}") return true;
        const std::size_t space = line.find(' ');
        if (space == std::string::npos) return false;
        const std::size_t next = line.find(' ', space + 1);
        const unsigned key = static_cast<unsigned>(std::stoul(line));
        const std::string type = line.substr(space + 1, next - space - 1);
        const std::string value = next == std::string::npos ? "" : line.substr(next + 1);
        if (type == "bool") writer.Add(key, value == "1");
        else if (type == "int") writer.Add(key, std::stoi(value));
        else if (type == "uint") writer.Add(key, static_cast<unsigned>(std::stoul(value)));
        else if (type == "text") writer.Add(key, value.c_str());
        else if (type == "map") {
            if (!Read(file, MapWriter{*writer.AddType(key, Type::dvt_TypedVariantMap)->GetValue().m_pkTypedVariantMap})) return false;
        } else if (type == "vector") {
            if (!Read(file, VectorWriter{*writer.AddType(key, Type::dvt_TypedVariantVector)->GetValue().m_pkTypedVariantVector})) return false;
        } else return false;
    }
    return true;
}

} // namespace

bool ReadSettings(const char* path, Data::TypedVariantMap& settings) {
    std::ifstream file(path);
    return file && Read(file, MapWriter{settings}) && file.eof();
}
