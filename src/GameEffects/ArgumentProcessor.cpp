#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "Simulation/Movement/UnitDefinition.hpp"

#include <cctype>
#include <cmath>
#include <limits>

namespace Simulation::Modifiers {

DefinitionRef::DefinitionRef(Definition value) : definition(std::move(value)) {}

const GameEffects::ModifierId& DefinitionRef::GetId() const { return definition->GetId(); }

GameEffects::ModifierTypeId DefinitionRef::GetTypeId() const { return definition->GetTypeId(); }

bool DefinitionRef::IsPermanent() const { return definition->IsPermanent(); }

bool DefinitionRef::IsRunOnce() const { return definition->IsRunOnce(); }

bool DefinitionRef::IsNewOnly() const { return definition->IsNewOnly(); }

bool DefinitionRef::IsRepeatable() const { return definition->IsRepeatable(); }

std::uint16_t DefinitionRef::GetOwnerStackLimit() const { return definition->GetOwnerStackLimit(); }

std::uint16_t DefinitionRef::GetSubjectStackLimit() const { return definition->GetSubjectStackLimit(); }

const GameEffects::ArgumentList& DefinitionRef::GetArguments() const { return definition->GetArguments(); }

GameEffects::ArgumentList& DefinitionRef::EditArguments() {
    if (edited_ != definition) {
        edited_ = std::make_shared<GameEffects::SimpleModifierDefinition>(*definition);
        definition = edited_;
    }
    return edited_->EditArguments();
}

const GameEffects::RequirementSetId& DefinitionRef::GetOwnerRequirementSetId() const { return definition->GetOwnerRequirementSetId(); }

const GameEffects::RequirementSetId& DefinitionRef::GetSubjectRequirementSetId() const { return definition->GetSubjectRequirementSetId(); }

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

Id LexicalConversion::ToQ8(float value) {
    return FixedPointT<8>{value}.GetRaw();
}

}

namespace GameEffects {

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
ArgumentProcessor::ArgumentProcessor(const RequirementParameters& parameters)
    : m_Arguments(&parameters.Definition->GetArguments()), m_Owner(parameters.Context) {}

ArgumentProcessor::ArgumentProcessor(const Simulation::Requirements::Parameters& params,
                                     const std::function<Simulation::Modifiers::Object(const Simulation::Requirements::Object&)>& resolve)
    : m_Arguments(&params.definition->GetArguments()), m_Owner(resolve(params.context)) {}

// Linux XP2 RVA 0x2326130
ArgumentProcessor::ArgumentProcessor(const ArgumentList& arguments, const ModifierObjectReference& owner)
    : m_Arguments(&arguments), m_Owner(owner) {}

// Linux XP2 RVA 0x2326160
ArgumentProcessor::ArgumentProcessor(const EffectParameters& parameters)
    : m_Arguments(&parameters.Definition->GetArguments()),
      m_Owner(parameters.Owner) {}

ArgumentProcessor::ArgumentProcessor(const Simulation::Modifiers::Definition& definition, const Simulation::Modifiers::Object& owner)
    : m_Arguments(&definition->GetArguments()), m_Owner(owner) {}

// Linux XP2 RVA 0x20dd650
Simulation::Modifiers::Id ArgumentProcessor::GetDefinitionIndex(std::string_view key,
                                         const std::map<Simulation::Modifiers::Id, Simulation::Movement::UnitDefinition>& units, Simulation::Modifiers::Id fallback) const {
    std::string type;
    if (!TryGetValue(key, type)) return fallback;
    for (const auto& [index, unit] : units)
        if (type == unit.type.c_str()) return index;
    return fallback;
}

} // namespace GameEffects

namespace Simulation::Modifiers {

namespace {
Id definition_index(const GameEffects::ArgumentProcessor& args, std::string_view key,
                    std::span<const std::string> types, Id fallback) {
    std::string type;
    if (!args.TryGetValue(key, type)) return fallback;
    for (Id i = 0; i < std::ssize(types); ++i)
        if (types[i] == type) return i;
    return fallback;
}
} // namespace

}

namespace GameEffects {

// Linux XP2 RVA 0x20df550
Simulation::Modifiers::Id ArgumentProcessor::GetFeatureIndex(std::string_view key, std::span<const std::string> types, Simulation::Modifiers::Id fallback) const {
    return Simulation::Modifiers::definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x24208a0
Simulation::Modifiers::Id ArgumentProcessor::GetCivicIndex(std::string_view key, std::span<const std::string> types, Simulation::Modifiers::Id fallback) const {
    return Simulation::Modifiers::definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x20dd540
Simulation::Modifiers::Id ArgumentProcessor::GetYieldIndex(std::string_view key, std::span<const std::string> types, Simulation::Modifiers::Id fallback) const {
    return Simulation::Modifiers::definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x20ddf50
Simulation::Modifiers::Id ArgumentProcessor::GetImprovementIndex(std::string_view key, std::span<const std::string> types, Simulation::Modifiers::Id fallback) const {
    return Simulation::Modifiers::definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x2326350
const ArgumentDefinition* ArgumentProcessor::FindArgument(std::string_view name) const {
    const std::span<const ArgumentDefinition> arguments(*m_Arguments);
    for (const auto& arg : arguments)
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
bool ArgumentProcessor::Parse(const std::string& text, Simulation::Modifiers::Id& value) {
    const auto type = Simulation::Modifiers::LexicalConversion::GetLexicalType(text);
    if (type != Simulation::Modifiers::LexicalConversion::Integer && type != Simulation::Modifiers::LexicalConversion::Decimal) return false;
    float number = 0;
    Simulation::Modifiers::LexicalConversion::Convert(text, number);
    value = Simulation::Modifiers::LexicalConversion::ToQ8(number);
    return true;
}

// Linux XP2 RVA 0x2326530
Simulation::Modifiers::Id ArgumentProcessor::ProcessNumeric(const std::string& type, Simulation::Modifiers::Id value, const std::string& extra,
                                     const std::string& second) const {
    if (type.empty()) return value;
    const auto* fn = FindFunction(
        // Linux XP2 RVA 0x23f9110
        [&type](const ArgumentFunction& fn) { return type == fn.name; });
    Simulation::Modifiers::Id output = 0;
    if (fn && fn->evaluate(value, extra, second, output,
                           std::dynamic_pointer_cast<Objects::ModifierObject>(m_Owner))) return output;
    return value;
}

// Linux XP2 RVA 0x23263c0
bool ArgumentProcessor::TryGetValue(std::string_view name, bool& value) const {
    const auto* arg = FindArgument(name);
    return arg && Parse(arg->value, value);
}

// Linux XP2 RVA 0x2326460
bool ArgumentProcessor::TryGetValue(std::string_view name, Simulation::Modifiers::Id& value) const {
    const auto* arg = FindArgument(name);
    Simulation::Modifiers::Id parsed;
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
Simulation::Modifiers::Id ArgumentProcessor::GetNumericValue(std::string_view name, Simulation::Modifiers::Id fallback) const {
    Simulation::Modifiers::Id result;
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

} // namespace GameEffects

namespace Simulation::Modifiers {

namespace {
template<class T, class Parse>
T* ReadValues(const GameEffects::ArgumentDefinition* arg, std::array<T, 32>& out, Parse parse) {
    T* result = out.data();
    if (!arg) return result;
    std::vector<std::string> tokens;
    tokens.reserve(32);
    GameEffects::ArgumentProcessor::Tokenize(arg->value, tokens);
    for (const auto& token : tokens) {
        if (result == out.data() + out.size()) break;
        if (parse(token, *result)) ++result;
    }
    return result;
}
} // namespace

}

namespace GameEffects {

// Linux XP2 RVA 0x23267d0
bool* ArgumentProcessor::GetBooleanValues(std::string_view name, std::array<bool, 32>& out) const {
    return Simulation::Modifiers::ReadValues(FindArgument(name), out,
        [](const std::string& token, bool& result) { return Parse(token, result); });
}

// Linux XP2 RVA 0x2326b90
Simulation::Modifiers::Id* ArgumentProcessor::GetNumericValues(std::string_view name, std::array<Simulation::Modifiers::Id, 32>& out) const {
    const auto* arg = FindArgument(name);
    return Simulation::Modifiers::ReadValues(arg, out, [&](const std::string& token, Simulation::Modifiers::Id& result) {
        Simulation::Modifiers::Id parsed;
        if (!Parse(token, parsed)) return false;
        result = ProcessNumeric(arg->type, parsed, arg->extra, arg->second_extra);
        return true;
    });
}

// Linux XP2 RVA 0x2326cd0
std::string* ArgumentProcessor::GetStringValues(std::string_view name, std::array<std::string, 32>& out) const {
    return Simulation::Modifiers::ReadValues(FindArgument(name), out, [](const std::string& token, std::string& result) {
        result = token;
        return true;
    });
}

// XP2 pending 0x2325c10
void ArgumentFunction::Construct() {
    /* XP2 assembly
    0x2325c10: mov    rax,QWORD PTR [rip+0x17eb5b1]        # 3b111c8 <vtable for GameEffects::ArgumentFunction+0xe8ce8>
    0x2325c17: add    rax,0x10
    0x2325c1b: mov    QWORD PTR [rdi],rax
    0x2325c1e: jmp    1f89130 <GameEffects::ArgumentFunction::Add(GameEffects::ArgumentFunction*)@plt>
    */
    ::xp2::unimplemented(0x2325c10);
}

// XP2 pending 0x2325cd0
// XP2 pending 0x233df80
void ArgumentFunction::Destruct() {
    /* XP2 assembly
    0x2325cd0: ud2
    */
    /* XP2 assembly
    0x233df80: push   rax
    0x233df81: mov    rax,QWORD PTR [rip+0x17d3240]        # 3b111c8 <vtable for GameEffects::ArgumentFunction+0xe8ce8>
    0x233df88: add    rax,0x10
    0x233df8c: mov    QWORD PTR [rdi],rax
    0x233df8f: call   1f355a0 <GameEffects::ArgumentFunction::Remove(GameEffects::ArgumentFunction*)@plt>
    0x233df94: pop    rax
    0x233df95: ret
    0x233df96: mov    rdi,rax
    0x233df99: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2325cd0);
}

} // namespace GameEffects
