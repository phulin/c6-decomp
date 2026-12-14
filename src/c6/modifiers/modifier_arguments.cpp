#include "c6/fixed_point.hpp"
#include "c6/modifiers/modifier_arguments.hpp"
#include "c6/movement/movement.hpp"

#include <cctype>
#include <cmath>
#include <limits>

namespace c6::modifiers {

// Linux XP2 RVA 0x2326da0
LexicalConversion::Type LexicalConversion::GetLexicalType(const std::string& value) {
    if (value.empty()) return Null;
    if (value.size() >= 4 && std::toupper(value[0] & 255) == 'N' && std::toupper(value[1] & 255) == 'U' &&
        std::toupper(value[2] & 255) == 'L' && std::toupper(value[3] & 255) == 'L') return Null;
    const auto digit = [](char c) { return c >= '0' && c <= '9'; };
    bool point = false;
    for (std::size_t i = 0; i < value.size(); ++i) {
        if ((i == 0 && value[i] == '-') || digit(value[i])) continue;
        if (point || value[i] != '.' || !digit(value[i + 1])) return Text;
        point = true;
    }
    return point ? Decimal : Integer;
}

// Linux XP2 RVA 0x2326e80
bool LexicalConversion::Convert(const std::string& value, float& out) {
    out = std::stof(value);
    return true;
}

// Linux XP2 RVA 0x1fceb70
Id LexicalConversion::ToQ8(float value) {
    return FixedPointT<8>::FromFloat(value);
}

// Linux XP2 RVA 0x2325ce0
std::vector<ArgumentFunction*>& ArgumentFunction::GetFunctions() {
    static std::vector<ArgumentFunction*> functions;
    return functions;
}

// Linux XP2 RVA 0x2325c30
void ArgumentFunction::Add(ArgumentFunction* fn) { GetFunctions().push_back(fn); }

// Linux XP2 RVA 0x2325c80
void ArgumentFunction::Remove(ArgumentFunction* fn) { std::erase(GetFunctions(), fn); }

// Linux XP2 RVA 0x2326200
ArgumentProcessor::ArgumentProcessor(const requirements::Parameters& params,
                                     const std::function<Object(const requirements::Object&)>& resolve)
    : arguments_(params.definition->GetArguments()), owner_(resolve(params.context)) {}

// Linux XP2 RVA 0x2326130
ArgumentProcessor::ArgumentProcessor(const ModifierArguments& arguments, const Object& owner)
    : arguments_(arguments), owner_(owner) {}

// Linux XP2 RVA 0x2326160
ArgumentProcessor::ArgumentProcessor(const Definition& definition, const Object& owner)
    : arguments_(definition->GetArguments()), owner_(owner) {}

// Linux XP2 RVA 0x20dd650
Id ArgumentProcessor::GetDefinitionIndex(std::string_view key,
                                         const std::map<Id, movement::UnitDefinition>& units, Id fallback) const {
    std::string type;
    if (!TryGetValue(key, type)) return fallback;
    for (const auto& [index, unit] : units)
        if (type == unit.type.c_str()) return index;
    return fallback;
}

namespace {
Id definition_index(const ArgumentProcessor& args, std::string_view key,
                    std::span<const std::string> types, Id fallback) {
    std::string type;
    if (!args.TryGetValue(key, type)) return fallback;
    for (Id i = 0; i < std::ssize(types); ++i)
        if (types[i] == type) return i;
    return fallback;
}
} // namespace

// Linux XP2 RVA 0x20df550
Id ArgumentProcessor::GetFeatureIndex(std::string_view key, std::span<const std::string> types, Id fallback) const {
    return definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x24208a0
Id ArgumentProcessor::GetCivicIndex(std::string_view key, std::span<const std::string> types, Id fallback) const {
    return definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x20dd540
Id ArgumentProcessor::GetYieldIndex(std::string_view key, std::span<const std::string> types, Id fallback) const {
    return definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x20ddf50
Id ArgumentProcessor::GetImprovementIndex(std::string_view key, std::span<const std::string> types, Id fallback) const {
    return definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x2326350
const ArgumentDefinition* ArgumentProcessor::FindArgument(std::string_view name) const {
    for (const auto& arg : arguments_)
        if (name == arg.name.c_str()) return &arg;
    return nullptr;
}

// Linux XP2 RVA 0x23262a0
bool ArgumentProcessor::GetArgumentDependencies(std::string_view name, bool& dependent) const {
    const auto* arg = FindArgument(name);
    if (!arg) return false;
    dependent = false;
    if (!arg->type.empty()) {
        const auto* fn = FindFunction(
            // Linux XP2 RVA 0x23f90a0
            [arg](const ArgumentFunction& fn) { return arg->type == fn.name; });
        if (fn) dependent = fn->dependent;
    }
    return true;
}

// Linux XP2 RVA 0x23263f0
bool ArgumentProcessor::Parse(const std::string& text, bool& value) {
    if (text.empty()) return false;
    switch (text.front()) {
        case '0': case 'F': case 'f': value = false; return true;
        case '1': case 'T': case 't': value = true; return true;
        default: return false;
    }
}

// Linux XP2 RVA 0x23264e0
bool ArgumentProcessor::Parse(const std::string& text, Id& value) {
    const auto type = LexicalConversion::GetLexicalType(text);
    if (type != LexicalConversion::Integer && type != LexicalConversion::Decimal) return false;
    float number = 0;
    LexicalConversion::Convert(text, number);
    value = LexicalConversion::ToQ8(number);
    return true;
}

// Linux XP2 RVA 0x2326530
Id ArgumentProcessor::ProcessNumeric(const std::string& type, Id value, const std::string& extra,
                                     const std::string& second) const {
    if (type.empty()) return value;
    const auto* fn = FindFunction(
        // Linux XP2 RVA 0x23f9110
        [&type](const ArgumentFunction& fn) { return type == fn.name; });
    Id output = 0;
    if (fn && fn->evaluate(value, extra, second, output, owner_)) return output;
    return value;
}

// Linux XP2 RVA 0x23263c0
bool ArgumentProcessor::TryGetValue(std::string_view name, bool& value) const {
    const auto* arg = FindArgument(name);
    return arg && Parse(arg->value, value);
}

// Linux XP2 RVA 0x2326460
bool ArgumentProcessor::TryGetValue(std::string_view name, Id& value) const {
    const auto* arg = FindArgument(name);
    Id parsed;
    if (!arg || !Parse(arg->value, parsed)) return false;
    value = ProcessNumeric(arg->type, parsed, arg->extra, arg->second_extra);
    return true;
}

// Linux XP2 RVA 0x2326620
bool ArgumentProcessor::TryGetValue(std::string_view name, std::string& value) const {
    const auto* arg = FindArgument(name);
    if (!arg) return false;
    value = arg->value;
    return true;
}

// Linux XP2 RVA 0x2326650
bool ArgumentProcessor::GetBooleanValue(std::string_view name, bool fallback) const {
    bool result;
    return TryGetValue(name, result) ? result : fallback;
}

// Linux XP2 RVA 0x2326690
Id ArgumentProcessor::GetNumericValue(std::string_view name, Id fallback) const {
    Id result;
    return TryGetValue(name, result) ? result : fallback;
}

// Linux XP2 RVA 0x2326720
std::string ArgumentProcessor::GetStringValue(std::string_view name, const std::string& fallback) const {
    const auto* arg = FindArgument(name);
    return arg ? arg->value : fallback;
}

// Linux XP2 RVA 0x2326760
std::string ArgumentProcessor::GetStringValue(std::string_view name, const char* fallback) const {
    const auto* arg = FindArgument(name);
    return arg ? arg->value : fallback ? fallback : "";
}

// Linux XP2 RVA 0x2326ea0
void ArgumentProcessor::Trim(std::string& text) {
    while (!text.empty() && std::isspace(static_cast<unsigned char>(text.back()))) text.pop_back();
    const auto start = std::find_if_not(text.begin(), text.end(),
        [](unsigned char c) { return std::isspace(c); });
    text.erase(text.begin(), start);
}

// Linux XP2 RVA 0x23268a0
void ArgumentProcessor::Tokenize(const std::string& text, std::vector<std::string>& out) {
    auto start = text.find_first_not_of(',');
    while (start != std::string::npos) {
        const auto end = text.find(',', start);
        auto token = text.substr(start, end - start);
        Trim(token);
        out.push_back(std::move(token));
        start = text.find_first_not_of(',', end);
    }
}

namespace {
template<class T, class Parse>
T* ReadValues(const ArgumentDefinition* arg, std::array<T, 32>& out, Parse parse) {
    T* result = out.data();
    if (!arg) return result;
    std::vector<std::string> tokens;
    tokens.reserve(32);
    ArgumentProcessor::Tokenize(arg->value, tokens);
    for (const auto& token : tokens) {
        if (result == out.data() + out.size()) break;
        if (parse(token, *result)) ++result;
    }
    return result;
}
} // namespace

// Linux XP2 RVA 0x23267d0
bool* ArgumentProcessor::GetBooleanValues(std::string_view name, std::array<bool, 32>& out) const {
    return ReadValues(FindArgument(name), out,
        [](const std::string& token, bool& result) { return Parse(token, result); });
}

// Linux XP2 RVA 0x2326b90
Id* ArgumentProcessor::GetNumericValues(std::string_view name, std::array<Id, 32>& out) const {
    const auto* arg = FindArgument(name);
    return ReadValues(arg, out, [&](const std::string& token, Id& result) {
        Id parsed;
        if (!Parse(token, parsed)) return false;
        result = ProcessNumeric(arg->type, parsed, arg->extra, arg->second_extra);
        return true;
    });
}

// Linux XP2 RVA 0x2326cd0
std::string* ArgumentProcessor::GetStringValues(std::string_view name, std::array<std::string, 32>& out) const {
    return ReadValues(FindArgument(name), out, [](const std::string& token, std::string& result) {
        result = token;
        return true;
    });
}

} // namespace c6::modifiers
