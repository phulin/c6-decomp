#include "GameCore/Definition/Project.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "Simulation/Movement/UnitDefinition.hpp"

#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Modifiers;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void processor_lifetime() {
    GameEffects::ArgumentList arguments{{"Amount", "2"}};
    GameEffects::ModifierObjectReference owner = std::make_shared<GameEffects::Objects::ModifierObject>(7);
    std::weak_ptr<GameEffects::IModifierObject> observer = owner;
    {
        GameEffects::ArgumentProcessor processor(arguments, owner);
        check(observer.use_count() == 2 && processor.FindArgument("Amount") == &arguments.front(),
              "processor borrows the list and retains one owner");
    }
    check(observer.use_count() == 1, "stack destruction releases only the processor reference");
    struct Derived final : GameEffects::ArgumentProcessor {
        using ArgumentProcessor::ArgumentProcessor;
        ~Derived() override = default;
    };
    std::unique_ptr<GameEffects::ArgumentProcessor> processor = std::make_unique<Derived>(arguments, owner);
    owner.reset();
    check(observer.use_count() == 1 && processor->GetNumericValue("Amount", 0) == 512,
          "processor holds the last reference during evaluation");
    processor.reset();
    check(observer.expired() && arguments.front().value == "2", "virtual delete leaves caller arguments intact");
}

void registered_functions() {
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->arguments.emplace_back("X", "2", "Scale", "", "");
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(9);
    Simulation::Requirements::Parameters params{def, owner, {}};
    GameEffects::ArgumentProcessor p(params, [&](const auto& context) {
        check(context == owner, "resolve context, not subject");
        return owner;
    });
    GameEffects::ArgumentFunction fn{"Scale", true, [&](Id value, const auto&, const auto&, Id& result, const Object& obj) {
        check(obj == owner, "requirement owner retained");
        result = 3 * value;
        return true;
    }};
    auto& registered = GameEffects::ArgumentFunction::GetFunctions();
    check(registered.empty() && p.FindArgument("X") == &def->arguments.front(), "borrow definition arguments");
    GameEffects::ArgumentFunction::Add(&fn);
    GameEffects::ArgumentFunction::Add(&fn);
    bool dependent = false;
    check(registered.size() == 2 && p.GetArgumentDependencies("X", dependent) && dependent &&
          p.GetNumericValue("X", -1) == 1536, "late registration visible");
    GameEffects::ArgumentFunction::Remove(&fn);
    check(registered.empty() && p.GetNumericValue("X", -1) == 512, "remove all registrations");
}

void definitions() {
    GameEffects::ArgumentDefinition blank;
    check(blank == GameEffects::ArgumentDefinition{"", ""} && blank.type.empty() && blank.second_extra.empty(),
          "empty argument");
    const GameEffects::ArgumentDefinition row{"N", "V", "T", "E", "S"};
    check(row.name == "N" && row.value == "V" && row.type == "T" && row.extra == "E" &&
          row.second_extra == "S", "argument construction");
    for (auto member : {&GameEffects::ArgumentDefinition::name, &GameEffects::ArgumentDefinition::value, &GameEffects::ArgumentDefinition::type,
                        &GameEffects::ArgumentDefinition::extra, &GameEffects::ArgumentDefinition::second_extra}) {
        auto copy = row;
        (copy.*member) += "2";
        check(!(row == copy), "all five fields compared");
    }
    ModifierFlags flags;
    check(!flags.permanent && !flags.repeatable && !flags.run_once && !flags.new_only, "clear flags");
    flags.permanent = flags.repeatable = flags.run_once = flags.new_only = true;
    auto d = GameEffects::SimpleModifierDefinition::Create("A", 17, flags, {row, {"N", "2"}, {"n", "3"}},
                                               "owner", "subject", 4, 5);
    d.EditArguments().emplace_back("Z", "7");
    DefinitionRef view(std::make_shared<const GameEffects::SimpleModifierDefinition>(d));
    auto& arguments = view.EditArguments();
    arguments.clear();
    check(&view.EditArguments() == &arguments && view.GetArguments().empty() && d.GetArguments().size() == 4,
          "editing a read-only definition detaches the factory view once");
    auto override = GameEffects::SimpleModifierDefinition::WithArguments(d, {{"N", "X"}, {"N", "Y"}, {"A", "B"}});
    check(d.GetArguments().size() == 4 && d.GetArguments()[0] == row && d.IsRepeatable(), "base preserved");
    check(override.GetId() == "A" && override.GetTypeId() == 17 && override.IsRunOnce() &&
          override.IsPermanent() && override.IsNewOnly() && !override.IsRepeatable() &&
          override.GetOwnerStackLimit() == 4 && override.GetSubjectStackLimit() == 5 &&
          override.GetOwnerRequirementSetId() == "owner" && override.GetSubjectRequirementSetId() == "subject",
          "clone resets fourth flag");
    check(override.GetArguments() == ModifierArguments{{"n", "3"}, {"Z", "7"}, {"N", "X"},
          {"N", "Y"}, {"A", "B"}}, "replace exact keys, retain order and duplicates");
}

void unit_index() {
    const std::map<Id, Simulation::Movement::UnitDefinition> units{{3, {"UNIT_TRADER"}}, {9, {"UNIT_TRADER"}}};
    ModifierArguments values{{"UnitType", "unit_trader"}};
    GameEffects::ArgumentProcessor args(values, {});
    check(args.GetDefinitionIndex("Missing", units, 12) == 12 &&
          args.GetDefinitionIndex("UnitType", units, -1) == -1, "missing and case-sensitive unit type");
    values.front().value = "UNIT_TRADER";
    check(args.GetDefinitionIndex("UnitType", units, -1) == 3 &&
          args.GetDefinitionIndex("UnitType", {}, 5) == 5, "first matching collection index or caller fallback");
}

using GameCore::Definition::DefinitionCollectionWithTypeIndex;

template<class T, class Initialize>
void check_index_lookup(Initialize initialize) {
    DefinitionCollectionWithTypeIndex<T> rows;
    ModifierArguments values{{"Key", "TYPE"}, {"Key", "OTHER"}};
    GameEffects::ArgumentProcessor args(values, {});
    constexpr std::uint32_t fallback = 0xf1234567u;
    check(args.GetDefinitionIndex("Key", rows, fallback) == fallback, "empty definitions");
    for (auto id : {13, 8, 2}) {
        auto row = std::make_unique<T>();
        initialize(*row, id == 13 ? "OTHER" : "TYPE", id);
        rows.push_back(std::move(row));
    }
    check(args.GetDefinitionIndex("Missing", rows, fallback) == fallback, "missing argument");
    const GameEffects::ArgumentProcessor::ArgumentName key("KeySuffix", 3);
    check(args.GetDefinitionIndex(key, rows, fallback) == 8, "first stored index for a bounded argument name");
    for (const std::string value : {"type", " TYPE", "TYP", "TYPE "}) {
        values.front().value = value;
        check(args.GetDefinitionIndex("Key", rows, fallback) == fallback, "exact scalar name");
    }
    values.front().value.assign("TYPE\0x", 6);
    check(args.GetDefinitionIndex("Key", rows, fallback) == fallback, "argument retains embedded NUL");
}

template<class T, class Index>
void index_lookup(std::string T::*name, Index T::*index) {
    check_index_lookup<T>([=](T& row, const char* type, int id) {
        row.*name = type;
        row.*index = id;
    });
}

template<class T>
void index_lookup(void (T::*set_type)(const char*)) {
    check_index_lookup<T>([=](T& row, const char* type, int id) {
        (row.*set_type)(type);
        row.SetCollectionIndex(id);
    });
}

template<class T>
void hash_lookup(std::string T::*name, std::uint32_t T::*hash) {
    DefinitionCollectionWithTypeIndex<T> rows;
    ModifierArguments values{{"Key", "TYPE"}};
    GameEffects::ArgumentProcessor args(values, {});
    constexpr std::uint64_t fallback = 0xabcdef0112345678ull;
    check(args.GetDefinitionHash("Key", rows, fallback) == fallback, "64-bit empty fallback");
    for (auto id : {3u, 0xf1234567u, 7u}) {
        auto row = std::make_unique<T>();
        row.get()->*name = id == 3 ? "OTHER" : "TYPE";
        row.get()->*hash = id;
        rows.push_back(std::move(row));
    }
    check(args.GetDefinitionHash("Key", rows, fallback) == 0xf1234567ull, "first stored hash zero extended");
    values.front().value = "type";
    check(args.GetDefinitionHash("Key", rows, fallback) == fallback &&
          args.GetDefinitionHash("Missing", rows, fallback) == fallback, "64-bit fallback for failed lookups");
}

template<class T>
void index_list(std::string T::*name, std::uint32_t T::*index) {
    DefinitionCollectionWithTypeIndex<T> rows;
    ModifierArguments values{{"Key", " Y ,,,X,missing,y, Y,X "}};
    GameEffects::ArgumentProcessor args(values, {});
    GameEffects::ArgumentProcessor::ArgumentIndexList result;
    result.fill(77);
    check(args.GetDefinitionIndices("Key", rows, result) == result.begin(), "no rows");
    for (auto id : {5u, 0xffffffffu, 2u}) {
        auto row = std::make_unique<T>();
        row.get()->*name = id == 0xffffffffu ? "Y" : "X";
        row.get()->*index = id;
        rows.push_back(std::move(row));
    }
    auto expected = result;
    const std::array prefix{0xffffffffu, 5u, 2u, 0xffffffffu, 5u, 2u};
    std::copy(prefix.begin(), prefix.end(), expected.begin());
    check(args.GetDefinitionIndices("Key", rows, result) == result.begin() + 6 && result == expected,
          "all matches in token then collection order, untouched tail");
    check(args.GetDefinitionIndices("Absent", rows, result) == result.begin() && result == expected,
          "missing list leaves output alone");
    values.front().value.clear();
    for (int i = 0; i < 32; ++i) values.front().value += "Y,";
    values.front().value += "X";
    expected.fill(0xffffffffu);
    check(args.GetDefinitionIndices("Key", rows, result) == result.end() && result == expected,
          "exactly 32 matches");
    values.front().value.insert(0, "X,");
    check(args.GetDefinitionIndices("Key", rows, result) == result.end() && result.front() == 5 &&
          result[1] == 2 && result.back() == 0xffffffffu, "bound duplicate expansion");
}

void type_names() {
    GameCore::Definition::Governor governor{};
    GameCore::Definition::GreatPersonIndividual person{};
    GameCore::Definition::RealismSetting realism{};
    governor.governor_type = "GOVERNOR";
    person.m_GreatPersonIndividualType = "PERSON";
    realism.m_RealismSettingType = "REALISM";
    check(governor.GetTypeName() == governor.governor_type.c_str() &&
          person.GetTypeName() == person.m_GreatPersonIndividualType.c_str() &&
          realism.GetTypeName() == realism.m_RealismSettingType.c_str(), "borrowed definition names");
}

void definition_lookups() {
    using namespace GameCore::Definition;
    index_lookup(&Belief::m_BeliefType, &Belief::m_CollectionIndex);
    index_lookup(&Civilization::m_CivilizationType, &Civilization::m_CollectionIndex);
    index_lookup(&Difficulty::m_DifficultyType, &Difficulty::m_CollectionIndex);
    index_lookup(&DiplomaticAction::m_DiplomaticActionType, &DiplomaticAction::m_CollectionIndex);
    index_lookup(&DiplomaticVisibilitySource::m_VisibilitySourceType, &DiplomaticVisibilitySource::m_CollectionIndex);
    index_lookup(&District::m_DistrictType, &District::m_CollectionIndex);
    index_lookup(&Era::m_EraType, &Era::m_CollectionIndex);
    index_lookup(&Government::type, &Government::collection_index);
    index_lookup(&GovernmentSlot::m_GovernmentSlotType, &GovernmentSlot::m_CollectionIndex);
    index_lookup(&Governor::governor_type, &Governor::collection_index);
    index_lookup(&GovernorPromotion::m_GovernorPromotionType, &GovernorPromotion::m_CollectionIndex);
    index_lookup(&GreatPersonClass::m_GreatPersonClassType, &GreatPersonClass::m_CollectionIndex);
    index_lookup(&GreatPersonIndividual::m_GreatPersonIndividualType, &GreatPersonIndividual::m_CollectionIndex);
    index_lookup(&GreatWorkObjectType::m_GreatWorkObjectType, &GreatWorkObjectType::m_CollectionIndex);
    index_lookup(&Happiness::m_HappinessType, &Happiness::m_CollectionIndex);
    index_lookup(&HeroClass::SetHeroClassType);
    index_lookup(&Leader::m_LeaderType, &Leader::m_CollectionIndex);
    index_lookup(&MinorCivBonus::m_MinorCivBonusType, &MinorCivBonus::m_CollectionIndex);
    index_lookup(&Policy::m_PolicyType, &Policy::m_CollectionIndex);
    index_lookup(&Project::type, &Project::collection_index);
    index_lookup(&RandomEvent::m_RandomEventType, &RandomEvent::m_CollectionIndex);
    index_lookup(&Religion::m_ReligionType, &Religion::m_CollectionIndex);
    index_lookup(&Resolution::type, &Resolution::id);
    index_lookup(&Resource::name, &Resource::collection_index);
    index_lookup(&Route::type, &Route::collection_index);
    index_lookup(&Technology::type_name, &Technology::collection_index);
    index_lookup(&Terrain::name, &Terrain::collection_index);
    index_lookup(&UnitAbility::m_UnitAbilityType, &UnitAbility::m_CollectionIndex);
    index_lookup(&UnitOperation::operation_type, &UnitOperation::index);
    index_lookup(&UnitPromotion::m_UnitPromotionType, &UnitPromotion::m_CollectionIndex);
    index_lookup(&UnitPromotionClass::m_PromotionClassType, &UnitPromotionClass::m_CollectionIndex);
    index_lookup(&WMD::SetWeaponType);

    index_list(&Building::m_BuildingType, &Building::m_CollectionIndex);
    index_list(&DiplomaticAction::m_DiplomaticActionType, &DiplomaticAction::m_CollectionIndex);
    index_list(&District::m_DistrictType, &District::m_CollectionIndex);
    index_list(&GovernmentSlot::m_GovernmentSlotType, &GovernmentSlot::m_CollectionIndex);
    index_list(&Improvement::m_ImprovementType, &Improvement::m_CollectionIndex);
    index_list(&Resource::name, &Resource::collection_index);
    index_list(&Unit::m_UnitType, &Unit::m_CollectionIndex);
    index_list(&UnitPromotion::m_UnitPromotionType, &UnitPromotion::m_CollectionIndex);
    index_list(&Yield::m_YieldType, &Yield::m_CollectionIndex);

    hash_lookup(&Civilization::m_CivilizationType, &Civilization::m_CivilizationTypeHash);
    hash_lookup(&EmergencyAlliance::m_EmergencyType, &EmergencyAlliance::m_EmergencyTypeHash);
    hash_lookup(&Leader::m_LeaderType, &Leader::m_LeaderTypeHash);
    hash_lookup(&RealismSetting::m_RealismSettingType, &RealismSetting::m_RealismSettingTypeHash);
    hash_lookup(&TerrainClass::m_TerrainClassType, &TerrainClass::m_TerrainClassTypeHash);
    hash_lookup(&UnitPromotionClass::m_PromotionClassType, &UnitPromotionClass::m_PromotionClassTypeHash);
    hash_lookup(&Victory::m_VictoryType, &Victory::m_VictoryTypeHash);
}

void lexical() {
    using L = LexicalConversion;
    check(L::GetLexicalType("") == L::Null && L::GetLexicalType("nUlLname") == L::Null &&
          L::GetLexicalType("-") == L::Integer && L::GetLexicalType("-23") == L::Integer &&
          L::GetLexicalType("-.15") == L::Decimal && L::GetLexicalType(".5") == L::Decimal,
          "numeric classification");
    for (const auto* text : {"1.", "+2", " 1", "1e4", "2-1", "0.1.2", "none"})
        check(L::GetLexicalType(text) == L::Text, "non-numeric");
    float value = 0;
    check(L::Convert("-.5", value) && value == -0.5f && L::ToQ8(value) == -128 &&
          L::ToQ8(-1.0001f) == -257 && L::ToQ8(1.0001f) == 256, "floor with unsigned low byte");
    Id q8 = 8;
    check(!GameEffects::ArgumentProcessor::Parse("3.", q8) && q8 == 8 &&
          GameEffects::ArgumentProcessor::Parse("-0.1", q8) && q8 == -26, "Q8 parsing");
    bool flag = true;
    for (const auto* text : {"0.5", "F", "foo"})
        check(GameEffects::ArgumentProcessor::Parse(text, flag) && !flag, "false first byte");
    for (const auto* text : {"17", "T", "two"})
        check(GameEffects::ArgumentProcessor::Parse(text, flag) && flag, "true first byte");
    check(!GameEffects::ArgumentProcessor::Parse("", flag) && !GameEffects::ArgumentProcessor::Parse("yes", flag) && flag,
          "invalid boolean leaves output");
}

void scalars() {
    const std::string names[]{"abc", "ABC", "ABC"};
    ModifierArguments lookup{{"Name", "ABC"}, {"Other", "Abc"}};
    GameEffects::ArgumentProcessor indices(lookup, {});
    check(indices.GetFeatureIndex("Name", names, -1) == 1 && indices.GetFeatureIndex("Other", names, 9) == 9 &&
          indices.GetFeatureIndex("Missing", names, 7) == 7, "feature first exact match and fallback");
    check(indices.GetCivicIndex("Name", names, -1) == 1 && indices.GetCivicIndex("Other", names, 9) == 9 &&
          indices.GetCivicIndex("Missing", names, 7) == 7, "civic first exact match and fallback");
    check(indices.GetYieldIndex("Name", names, -1) == 1 && indices.GetYieldIndex("Other", names, 9) == 9 &&
          indices.GetYieldIndex("Missing", names, 7) == 7, "yield exact match and fallback");
    check(indices.GetImprovementIndex("Name", names, -1) == 1 &&
          indices.GetImprovementIndex("Other", names, 3) == 3 &&
          indices.GetImprovementIndex("Missing", names, 5) == 5, "improvement exact match and fallback");
    const auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    ModifierArguments args{{"Amount", "1.25", "Scale", "A", "B"}, {"Amount", "4"},
                           {"Text", "Test"}, {"Bad", "not numeric"}, {"Unknown", "-1", "Missing", "", ""}};
    GameEffects::ArgumentProcessor p(args, owner);
    int calls = 0;
    GameEffects::ArgumentFunction functions[]{{"Scale", true,
        [&](Id input, auto& a, auto& b, Id& out, const Object& context) {
            check(input == 320 && out == 0 && a == "A" && b == "B" && context == owner, "function context");
            ++calls;
            out = 900;
            return calls == 1;
        }}, {"Scale", false, {}}};
    p.functions = functions;
    check(p.FindArgument("Amount") == &args.front() && !p.FindArgument("amount"), "first exact match");
    bool dependent = true;
    check(!p.GetArgumentDependencies("none", dependent) && dependent &&
          p.GetArgumentDependencies("Text", dependent) && !dependent &&
          p.GetArgumentDependencies("Amount", dependent) && dependent &&
          p.GetArgumentDependencies("Unknown", dependent) && !dependent, "dependency lookup");
    Id number = -2;
    check(!p.TryGetValue("Bad", number) && number == -2 && p.TryGetValue("Amount", number) && number == 900 &&
          p.GetNumericValue("Amount", -3) == 320 && p.GetNumericValue("Bad", -3) == -3 && calls == 2,
          "first registered function, fallback after failed evaluation");
    check(p.ProcessNumeric("unknown", -42, "", "") == -42 && p.GetNumericValue("Unknown", 0) == -256,
          "unknown type preserves parsed input");
    bool flag = false;
    std::string text = "untouched";
    check(p.TryGetValue("Text", flag) && flag && p.GetBooleanValue("Bad", true) &&
          !p.GetBooleanValue("Unknown", false), "boolean fallbacks");
    check(!p.TryGetValue("missing", text) && text == "untouched" && p.TryGetValue("Text", text) &&
          text == "Test" && p.GetStringValue("missing", nullptr).empty() &&
          p.GetStringValue("Amount", std::string{"X"}) == "1.25" &&
          p.GetStringValue("missing", text) == text && p.GetStringValue("Bad", "") == "not numeric",
          "string overloads");
}

void arrays() {
    std::string text = " \ta b \r\n";
    GameEffects::ArgumentProcessor::Trim(text);
    check(text == "a b", "trim ends");
    std::vector<std::string> tokens{"start"};
    GameEffects::ArgumentProcessor::Tokenize(", ,1,, 2,\t,", tokens);
    check(tokens == std::vector<std::string>{"start", "", "1", "2", ""}, "trim after skipping commas");
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->arguments = {{"List", ",1,foo,,.5, T ,  ,0", "double", "", ""}, {"Long", std::string(20, ',')}};
    for (int i = 0; i < 34; ++i) def->arguments.back().value += std::to_string(i) + ",";
    GameEffects::ArgumentFunction fn{"double", false, [](Id n, auto&, auto&, Id& result, const Object&) {
        result = n * 2;
        return true;
    }};
    GameEffects::ArgumentProcessor p(def, {});
    p.functions = {&fn, 1};
    std::array<bool, 32> flags{};
    std::array<Id, 32> numbers{};
    std::array<std::string, 32> words{};
    check(p.GetBooleanValues("List", flags) == flags.data() + 4 && flags[0] && !flags[1] &&
          flags[2] && !flags[3], "compact parsed flags");
    check(p.GetNumericValues("List", numbers) == numbers.data() + 3 && numbers[0] == 512 &&
          numbers[1] == 256 && numbers[2] == 0, "process each numeric token");
    check(p.GetStringValues("List", words) == words.data() + 6 && words[1] == "foo" &&
          words[4].empty() && words[5] == "0", "preserve all tokens");
    check(p.GetStringValues("Long", words) == words.end() && words.back() == "31" &&
          p.GetNumericValues("absent", numbers) == numbers.begin() && numbers[0] == 512,
          "respect array bounds and return end of written segment");
}
} // namespace

int main() {
    try {
        processor_lifetime();
        registered_functions();
        definitions();
        unit_index();
        type_names();
        definition_lookups();
        lexical();
        scalars();
        arrays();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2325c10 ArgumentFunction::ArgumentFunction
// XP2 test 0x2325cd0 ArgumentFunction::~ArgumentFunction
// XP2 test 0x233df80 ArgumentFunction::~ArgumentFunction
