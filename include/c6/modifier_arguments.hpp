#pragma once

#include "c6/modifiers.hpp"

#include <span>

namespace c6::modifiers {

struct LexicalConversion {
    enum Type : Id { Null, Integer, Decimal, Text };
    static Type GetLexicalType(const std::string&);
    static bool Convert(const std::string&, float&);
    static Id ToQ8(float);
};

struct ArgumentFunction {
    std::string name;
    bool dependent;
    std::function<bool(Id value_q8, const std::string& extra, const std::string& second_extra,
                       Id& result_q8, const Object&)> evaluate;
};

class ArgumentProcessor {
public:
    ArgumentProcessor(const ModifierArguments&, const Object&);
    ArgumentProcessor(const Definition&, const Object&);
    std::span<const ArgumentFunction> functions{};

    const ArgumentDefinition* FindArgument(std::string_view) const;
    bool GetArgumentDependencies(std::string_view, bool&) const;
    static bool Parse(const std::string&, bool&);
    static bool Parse(const std::string&, Id&);
    Id ProcessNumeric(const std::string& type, Id value_q8, const std::string& extra,
                      const std::string& second_extra) const;
    bool TryGetValue(std::string_view, bool&) const;
    bool TryGetValue(std::string_view, Id&) const;
    bool TryGetValue(std::string_view, std::string&) const;
    bool GetBooleanValue(std::string_view, bool fallback) const;
    Id GetNumericValue(std::string_view, Id fallback_q8) const;
    std::string GetStringValue(std::string_view, const std::string& fallback) const;
    std::string GetStringValue(std::string_view, const char* fallback) const;
    static void Trim(std::string&);
    static void Tokenize(const std::string&, std::vector<std::string>&);
    bool* GetBooleanValues(std::string_view, std::array<bool, 32>&) const;
    Id* GetNumericValues(std::string_view, std::array<Id, 32>&) const;
    std::string* GetStringValues(std::string_view, std::array<std::string, 32>&) const;

private:
    const ModifierArguments& arguments_;
    Object owner_;
};

} // namespace c6::modifiers
