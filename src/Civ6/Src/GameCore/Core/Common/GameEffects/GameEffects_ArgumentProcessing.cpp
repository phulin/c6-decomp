#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include <utility>
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Reconstruction/inc/GameEffects/LexicalConversion/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include <algorithm>
#include <cctype>

namespace GameEffects {

// Linux XP2 RVA 0x2325d80
ArgumentDefinition::ArgumentDefinition(ArgumentString name, ArgumentString value)
    : Name(std::move(name)), Value(std::move(value)) {}

// Linux XP2 RVA 0x2325dd0
ArgumentDefinition::ArgumentDefinition(ArgumentString name, ArgumentString value,
                                       ArgumentString function, ArgumentString extra,
                                       ArgumentString secondExtra)
    : Name(std::move(name)), Value(std::move(value)), Function(std::move(function)),
      Extra(std::move(extra)), SecondExtra(std::move(secondExtra)) {}

} // namespace GameEffects

namespace GameEffects {

// Linux XP2 RVA 0x2325c30
void ArgumentFunction::Add(ArgumentFunction* fn) {
    GetFunctions().push_back(fn);
}

// Linux XP2 RVA 0x2325c80
void ArgumentFunction::Remove(ArgumentFunction* fn) {
    auto& functions = GetFunctions();
    functions.erase(std::remove(functions.begin(), functions.end(), fn), functions.end());
}

// Linux XP2 RVA 0x2325ce0
std::vector<ArgumentFunction*, Memory::Allocator<ArgumentFunction*>>& ArgumentFunction::GetFunctions() {
    static std::vector<ArgumentFunction*, Memory::Allocator<ArgumentFunction*>> ms_Instance;
    return ms_Instance;
}

namespace {

// Before C++17, noexcept was not part of the function pointer type.
// Keep XP2's potentially throwing comparator type for delimiter searches.
struct DelimiterTraits : std::char_traits<char> {
};

} // namespace

// Linux XP2 RVA 0x2326130
ArgumentProcessor::ArgumentProcessor(const ArgumentList& arguments, const ModifierObjectReference& owner)
    : m_Arguments(&arguments), m_Owner(owner) {}

// Linux XP2 RVA 0x2326160
ArgumentProcessor::ArgumentProcessor(const EffectParameters& parameters) {
    m_Arguments = &parameters.Definition->GetArguments();
    m_Owner = parameters.Owner;
}

// Linux XP2 RVA 0x2326200
ArgumentProcessor::ArgumentProcessor(const RequirementParameters& parameters) {
    m_Arguments = &parameters.Definition->GetArguments();
    m_Owner = parameters.Context;
}

// Linux XP2 RVA 0x23262a0
bool ArgumentProcessor::GetArgumentDependencies(ArgumentName name, bool& depends_on_owner) const {
    const auto* arg = FindArgument(name);
    if (!arg) return false;
    depends_on_owner = false;
    if (!arg->Function.empty()) {
        const auto& functions = ArgumentFunction::GetFunctions();
        const auto fn = std::find_if(functions.begin(), functions.end(),
            [&](const ArgumentFunction* f) { return arg->Function == f->GetTypeName(); });
        if (fn != functions.end()) depends_on_owner = (*fn)->DependsOnOwner();
    }
    return true;
}

// Linux XP2 RVA 0x23263c0
bool ArgumentProcessor::TryGetValue(ArgumentName name, bool& out_value) const {
    const auto* arg = FindArgument(name);
    if (arg) {
        if (Parse(arg->Value, out_value)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x23263f0
bool ArgumentProcessor::Parse(const ArgumentString& from, bool& to) {
    if (from.empty()) return false;
    const char first = from.front();
    if (first == '1' || first == 't' || first == 'T') { to = true; return true; }
    if (first == '0' || first == 'f' || first == 'F') { to = false; return true; }
    return false;
}

// Linux XP2 RVA 0x2326460
bool ArgumentProcessor::TryGetValue(ArgumentName name, ArgumentNumeric& out_value) const {
    const auto* arg = FindArgument(name);
    if (arg) {
        ArgumentNumeric base(0);
        if (Parse(arg->Value, base)) {
            out_value = ProcessNumeric(arg->Function, base, arg->Extra, arg->SecondExtra);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23264e0
bool ArgumentProcessor::Parse(const ArgumentString& from, ArgumentNumeric& to) {
    using LexicalConversion::LexicalType;
    const auto type = LexicalConversion::GetLexicalType(from);
    if (type == LexicalType::Integer || type == LexicalType::Real) {
        float value;
        if (LexicalConversion::Convert(from, value)) {
            to = value;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2326530
ArgumentNumeric ArgumentProcessor::ProcessNumeric(const ArgumentString& function,
    const ArgumentNumeric& base, const ArgumentString& extra, const ArgumentString& secondExtra) const {
    if (!function.empty()) {
        const auto& functions = ArgumentFunction::GetFunctions();
        const auto fn = std::find_if(functions.begin(), functions.end(),
            [&](const ArgumentFunction* f) { return function == f->GetTypeName(); });
        if (fn != functions.end()) {
            ArgumentNumeric result;
            if ((*fn)->Apply(base, extra, secondExtra, result, m_Owner)) return result;
        }
    }
    return base;
}

// Linux XP2 RVA 0x2326620
bool ArgumentProcessor::TryGetValue(ArgumentName name, ArgumentString& out_value) const {
    const auto* arg = FindArgument(name);
    if (!arg) return false;
    out_value = arg->Value;
    return true;
}

// Linux XP2 RVA 0x2326650
bool ArgumentProcessor::GetBooleanValue(ArgumentName name, bool default_value) const {
    const auto* arg = FindArgument(name);
    if (arg) {
        bool result;
        if (Parse(arg->Value, result)) return result;
    }
    return default_value;
}

// Linux XP2 RVA 0x2326690
ArgumentNumeric ArgumentProcessor::GetNumericValue(
    ArgumentName name, const ArgumentNumeric& default_value) const {
    const auto* arg = FindArgument(name);
    if (arg) {
        ArgumentNumeric base_value(0);
        if (Parse(arg->Value, base_value)) {
            ArgumentNumeric processed_value = ProcessNumeric(
                arg->Function, base_value, arg->Extra, arg->SecondExtra);
            return processed_value;
        }
    }
    return default_value;
}

// Linux XP2 RVA 0x2326720
ArgumentString ArgumentProcessor::GetStringValue(
    ArgumentName name, const ArgumentString& default_value) const {
    const auto* arg = FindArgument(name);
    return arg ? arg->Value : default_value;
}

// Linux XP2 RVA 0x2326760
ArgumentString ArgumentProcessor::GetStringValue(ArgumentName name, const char* default_value) const {
    const auto* arg = FindArgument(name);
    return arg ? arg->Value : ArgumentString(default_value ? default_value : "");
}

// XP2 requires at most 32 successful parses for Boolean and numeric lists
// and at most 32 tokens for string lists. Reserving tokens does not cap the input.
// Linux XP2 RVA 0x23267d0
auto ArgumentProcessor::GetBooleanValues(ArgumentName name, ArgumentBoolList& values) const
    -> ArgumentBoolList::iterator {
    if (const auto* arg = FindArgument(name)) {
        std::vector<std::string> tokens;
        tokens.reserve(MAX_ARGUMENT_ITEMS);
        Tokenize(arg->Value, tokens);
        std::uint32_t counter = 0;
        auto it = values.begin();
        for (auto& token : tokens) {
            bool result;
            if (Parse(token, result)) {
                values[counter] = result;
                ++counter;
            }
        }
        return it + counter;
    }
    return values.begin();
}

// Linux XP2 RVA 0x2326b90
auto ArgumentProcessor::GetNumericValues(ArgumentName name, ArgumentNumericList& values) const
    -> ArgumentNumericList::iterator {
    if (const auto* arg = FindArgument(name)) {
        std::vector<std::string> tokens;
        tokens.reserve(MAX_ARGUMENT_ITEMS);
        Tokenize(arg->Value, tokens);
        std::uint32_t counter = 0;
        auto it = values.begin();
        for (auto& token : tokens) {
            ArgumentNumeric value;
            if (Parse(token, value)) {
                ArgumentNumeric processed_value = ProcessNumeric(
                    arg->Function, value, arg->Extra, arg->SecondExtra);
                values[counter] = processed_value;
                ++counter;
            }
        }
        return it + counter;
    }
    return values.begin();
}

// Linux XP2 RVA 0x2326cd0
auto ArgumentProcessor::GetStringValues(ArgumentName name, ArgumentStringList& values) const
    -> ArgumentStringList::iterator {
    if (const auto* arg = FindArgument(name)) {
        std::vector<std::string> tokens;
        tokens.reserve(MAX_ARGUMENT_ITEMS);
        Tokenize(arg->Value, tokens);
        std::uint32_t counter = 0;
        auto it = values.begin();
        for (auto& token : tokens) {
            values[counter] = token;
            ++counter;
        }
        return it + counter;
    }
    return values.begin();
}

// Linux XP2 RVA 0x23268a0
void ArgumentProcessor::Tokenize(const std::string& text, std::vector<std::string>& out) const {
    const char* delimiter = ",";
    auto lastPos = text.find_first_not_of(delimiter);
    auto pos = text.find_first_of(delimiter, lastPos);
    while (pos != std::string::npos || lastPos != std::string::npos) {
        auto token = text.substr(lastPos, pos - lastPos);
        Trim(token);
        out.push_back(std::move(token));
        lastPos = text.find_first_not_of(delimiter, pos);
        pos = text.find_first_of(delimiter, lastPos);
    }
}

// Linux XP2 RVA 0x2326ea0
void ArgumentProcessor::Trim(std::string& text) const {
    // The Linux XP2 sysroot's glibc ctype.h explicitly supports signed char.
#if defined(__GLIBC__)
    const auto isSpace = ::isspace;
#else
    const auto isSpace = [](unsigned char c) { return std::isspace(c); };
#endif
    const auto rbegin = text.rbegin();
    const auto rend = text.rend();
    const auto last = std::find_if_not(rbegin, rend, isSpace);
    text.erase(rend - last, last - rbegin);

    const auto searchBegin = text.begin();
    text.erase(text.cbegin(), std::find_if_not(searchBegin, searchBegin + text.size(), isSpace));
}

} // namespace GameEffects
