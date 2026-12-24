#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ArgumentDefinition.hpp"

#include "FixedPointT.inl"
#include "GameEffects/ArgumentFunction.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
#include "GameEffects/RequirementParameters.hpp"

#include <algorithm>
#include <cctype>
#include <string_view>

namespace GameEffects {
namespace {

// Before C++17, noexcept was not part of the function pointer type.
// Keep XP2's potentially throwing comparator type for delimiter searches.
struct DelimiterTraits : std::char_traits<char> {
    static constexpr bool (*eq)(char, char) = std::char_traits<char>::eq;
};
using DelimiterView = std::basic_string_view<char, DelimiterTraits>;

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

// Linux XP2 RVA 0x20dd310
// Linux XP2 RVA 0x20e0c60
ArgumentProcessor::~ArgumentProcessor() = default;

// Linux XP2 RVA 0x2326350
const ArgumentDefinition* ArgumentProcessor::FindArgument(ArgumentName name) const {
    for (const auto& arg : *m_Arguments)
        if (name.compare(arg.Name.c_str()) == 0) return &arg;
    return nullptr;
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
    const auto first = static_cast<unsigned char>(from.front());
    switch (first) {
        case '0': case 'F': to = false; return true;
        case '1': case 'T': to = true; return true;
        default:
            if (first == 'f') { to = false; return true; }
            if (first == 't') { to = true; return true; }
            return false;
    }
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
        float value = 0;
        LexicalConversion::Convert(from, value);
        to = value;
        return true;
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
    if (const auto* arg = FindArgument(name)) return arg->Value;
    return default_value ? default_value : "";
}

// Linux XP2 RVA 0x23267d0
auto ArgumentProcessor::GetBooleanValues(ArgumentName name, ArgumentBoolList& values) const
    -> ArgumentBoolList::iterator {
    if (const auto* arg = FindArgument(name)) {
        std::vector<std::string> tokens;
        tokens.reserve(MAX_ARGUMENT_ITEMS);
        Tokenize(arg->Value, tokens);
        std::uint32_t counter = 0;
        auto it = values.begin();
        for (const auto& token : tokens) {
            // XP2 omits this limit. Tokenize can return more than 32 items.
            if (counter == values.size()) break;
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
            // XP2 omits this limit. Tokenize can return more than 32 items.
            if (counter == values.size()) break;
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
            // XP2 omits this limit. Tokenize can return more than 32 items.
            if (counter == values.size()) break;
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
    auto pos = DelimiterView(text.data(), text.size()).find_first_of(delimiter, lastPos);
    while (pos != std::string::npos || lastPos != std::string::npos) {
        auto token = text.substr(lastPos, pos - lastPos);
        Trim(token);
        out.push_back(std::move(token));
        lastPos = text.find_first_not_of(delimiter, pos);
        pos = DelimiterView(text.data(), text.size()).find_first_of(delimiter, lastPos);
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

    const auto eraseBegin = text.cbegin();
    const auto searchBegin = text.begin();
    text.erase(eraseBegin, std::find_if_not(searchBegin, searchBegin + text.size(), isSpace));
}

} // namespace GameEffects
