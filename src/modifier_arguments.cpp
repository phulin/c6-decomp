#include "c6/modifier_arguments.hpp"
#include "c6/movement.hpp"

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
    const float whole = std::floor(value);
    const auto truncate = [](float v) {
        return v >= -2147483648.0f && v < 2147483648.0f ? static_cast<Id>(v) : std::numeric_limits<Id>::min();
    };
    const auto fraction = truncate((value - whole) * 256.0f);
    return static_cast<Id>((std::uint32_t(truncate(whole)) << 8) | (fraction & 255));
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

#if 0 // XP2 scaffold
// GameEffects::ArgumentProcessor
// XP2 pending 0x20dd310
c6::modifiers::ArgumentProcessor::~ArgumentProcessor() {
    throw "TODO: reconstruct 0x20dd310";
}
// XP2 pending 0x20e0c60
c6::modifiers::ArgumentProcessor::~ArgumentProcessor() {
    throw "TODO: reconstruct 0x20e0c60";
}
// XP2 pending 0x2425220
uint64_t c6::modifiers::ArgumentProcessor::GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> & definitions, uint64_t default_value) const {
    throw "TODO: reconstruct 0x2425220";
}
// XP2 pending 0x2426630
uint64_t c6::modifiers::ArgumentProcessor::GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & definitions, uint64_t default_value) const {
    throw "TODO: reconstruct 0x2426630";
}
// XP2 pending 0x2426740
uint64_t c6::modifiers::ArgumentProcessor::GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & definitions, uint64_t default_value) const {
    throw "TODO: reconstruct 0x2426740";
}
// XP2 pending 0x2427160
uint64_t c6::modifiers::ArgumentProcessor::GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & definitions, uint64_t default_value) const {
    throw "TODO: reconstruct 0x2427160";
}
// XP2 pending 0x242b740
uint64_t c6::modifiers::ArgumentProcessor::GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> & definitions, uint64_t default_value) const {
    throw "TODO: reconstruct 0x242b740";
}
// XP2 pending 0x242d0d0
uint64_t c6::modifiers::ArgumentProcessor::GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & definitions, uint64_t default_value) const {
    throw "TODO: reconstruct 0x242d0d0";
}
// XP2 pending 0x242d740
uint64_t c6::modifiers::ArgumentProcessor::GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & definitions, uint64_t default_value) const {
    throw "TODO: reconstruct 0x242d740";
}
// XP2 pending 0x20dd540
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20dd540";
}
// XP2 pending 0x20dd760
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20dd760";
}
// XP2 pending 0x20dda00
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20dda00";
}
// XP2 pending 0x20ddf50
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20ddf50";
}
// XP2 pending 0x20de040
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20de040";
}
// XP2 pending 0x20de200
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20de200";
}
// XP2 pending 0x20de4a0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20de4a0";
}
// XP2 pending 0x20de760
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20de760";
}
// XP2 pending 0x20deff0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20deff0";
}
// XP2 pending 0x20df220
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20df220";
}
// XP2 pending 0x20df410
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20df410";
}
// XP2 pending 0x20df550
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20df550";
}
// XP2 pending 0x20df860
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20df860";
}
// XP2 pending 0x20dfa60
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20dfa60";
}
// XP2 pending 0x20e09b0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x20e09b0";
}
// XP2 pending 0x241f7b0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x241f7b0";
}
// XP2 pending 0x2420120
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x2420120";
}
// XP2 pending 0x24208a0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x24208a0";
}
// XP2 pending 0x2420990
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x2420990";
}
// XP2 pending 0x24255e0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x24255e0";
}
// XP2 pending 0x2425740
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x2425740";
}
// XP2 pending 0x2426380
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x2426380";
}
// XP2 pending 0x2427970
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x2427970";
}
// XP2 pending 0x2428190
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x2428190";
}
// XP2 pending 0x24299d0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x24299d0";
}
// XP2 pending 0x242a170
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242a170";
}
// XP2 pending 0x242aee0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242aee0";
}
// XP2 pending 0x242b0e0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242b0e0";
}
// XP2 pending 0x242b8e0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242b8e0";
}
// XP2 pending 0x242bc10
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242bc10";
}
// XP2 pending 0x242c090
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242c090";
}
// XP2 pending 0x242c370
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242c370";
}
// XP2 pending 0x242c5c0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242c5c0";
}
// XP2 pending 0x242c740
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242c740";
}
// XP2 pending 0x242d4d0
uint32_t c6::modifiers::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & definitions, uint32_t default_value) const {
    throw "TODO: reconstruct 0x242d4d0";
}
// XP2 pending 0x241fb30
std::__1::array<unsigned int, 32>::iterator c6::modifiers::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const {
    throw "TODO: reconstruct 0x241fb30";
}
// XP2 pending 0x241fca0
std::__1::array<unsigned int, 32>::iterator c6::modifiers::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const {
    throw "TODO: reconstruct 0x241fca0";
}
// XP2 pending 0x24205b0
std::__1::array<unsigned int, 32>::iterator c6::modifiers::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const {
    throw "TODO: reconstruct 0x24205b0";
}
// XP2 pending 0x2420ac0
std::__1::array<unsigned int, 32>::iterator c6::modifiers::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const {
    throw "TODO: reconstruct 0x2420ac0";
}
// XP2 pending 0x2421c80
std::__1::array<unsigned int, 32>::iterator c6::modifiers::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const {
    throw "TODO: reconstruct 0x2421c80";
}
// XP2 pending 0x2422df0
std::__1::array<unsigned int, 32>::iterator c6::modifiers::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const {
    throw "TODO: reconstruct 0x2422df0";
}
// XP2 pending 0x2423fd0
std::__1::array<unsigned int, 32>::iterator c6::modifiers::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const {
    throw "TODO: reconstruct 0x2423fd0";
}
// XP2 pending 0x2426f40
std::__1::array<unsigned int, 32>::iterator c6::modifiers::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const {
    throw "TODO: reconstruct 0x2426f40";
}
// XP2 pending 0x242b9d0
std::__1::array<unsigned int, 32>::iterator c6::modifiers::ArgumentProcessor::GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(c6::modifiers::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & definitions, c6::modifiers::ArgumentProcessor::ArgumentIndexList & values) const {
    throw "TODO: reconstruct 0x242b9d0";
}
#endif // XP2 scaffold
