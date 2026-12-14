#include "c6/modifier_arguments.hpp"
#include "c6/movement.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::modifiers;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void registered_functions() {
    auto def = std::make_shared<c6::requirements::Definition>();
    def->arguments.emplace_back("X", "2", "Scale", "", "");
    auto owner = std::make_shared<ModifierObject>(9);
    c6::requirements::Parameters params{def, owner, {}};
    ArgumentProcessor p(params, [&](const auto& context) {
        check(context == owner, "resolve context, not subject");
        return owner;
    });
    ArgumentFunction fn{"Scale", true, [&](Id value, const auto&, const auto&, Id& result, const Object& obj) {
        check(obj == owner, "requirement owner retained");
        result = 3 * value;
        return true;
    }};
    auto& registered = ArgumentFunction::GetFunctions();
    check(registered.empty() && p.FindArgument("X") == &def->arguments.front(), "borrow definition arguments");
    ArgumentFunction::Add(&fn);
    ArgumentFunction::Add(&fn);
    bool dependent = false;
    check(registered.size() == 2 && p.GetArgumentDependencies("X", dependent) && dependent &&
          p.GetNumericValue("X", -1) == 1536, "late registration visible");
    ArgumentFunction::Remove(&fn);
    check(registered.empty() && p.GetNumericValue("X", -1) == 512, "remove all registrations");
}

void definitions() {
    ArgumentDefinition blank;
    check(blank == ArgumentDefinition{"", ""} && blank.type.empty() && blank.second_extra.empty(),
          "empty argument");
    const ArgumentDefinition row{"N", "V", "T", "E", "S"};
    check(row.name == "N" && row.value == "V" && row.type == "T" && row.extra == "E" &&
          row.second_extra == "S", "argument construction");
    for (auto member : {&ArgumentDefinition::name, &ArgumentDefinition::value, &ArgumentDefinition::type,
                        &ArgumentDefinition::extra, &ArgumentDefinition::second_extra}) {
        auto copy = row;
        (copy.*member) += "2";
        check(!(row == copy), "all five fields compared");
    }
    ModifierFlags flags;
    check(!flags.permanent && !flags.repeatable && !flags.run_once && !flags.new_only, "clear flags");
    flags.permanent = flags.repeatable = flags.run_once = flags.new_only = true;
    auto d = SimpleModifierDefinition::Create("A", 17, flags, {row, {"N", "2"}, {"n", "3"}},
                                               "owner", "subject", 4, 5);
    d.EditArguments().emplace_back("Z", "7");
    auto override = SimpleModifierDefinition::WithArguments(d, {{"N", "X"}, {"N", "Y"}, {"A", "B"}});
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
    const std::map<Id, c6::movement::UnitDefinition> units{{3, {"UNIT_TRADER"}}, {9, {"UNIT_TRADER"}}};
    ModifierArguments values{{"UnitType", "unit_trader"}};
    ArgumentProcessor args(values, {});
    check(args.GetDefinitionIndex("Missing", units, 12) == 12 &&
          args.GetDefinitionIndex("UnitType", units, -1) == -1, "missing and case-sensitive unit type");
    values.front().value = "UNIT_TRADER";
    check(args.GetDefinitionIndex("UnitType", units, -1) == 3 &&
          args.GetDefinitionIndex("UnitType", {}, 5) == 5, "first matching collection index or caller fallback");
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
    check(!ArgumentProcessor::Parse("3.", q8) && q8 == 8 &&
          ArgumentProcessor::Parse("-0.1", q8) && q8 == -26, "Q8 parsing");
    bool flag = true;
    for (const auto* text : {"0.5", "F", "foo"})
        check(ArgumentProcessor::Parse(text, flag) && !flag, "false first byte");
    for (const auto* text : {"17", "T", "two"})
        check(ArgumentProcessor::Parse(text, flag) && flag, "true first byte");
    check(!ArgumentProcessor::Parse("", flag) && !ArgumentProcessor::Parse("yes", flag) && flag,
          "invalid boolean leaves output");
}

void scalars() {
    const std::string names[]{"abc", "ABC", "ABC"};
    ModifierArguments lookup{{"Name", "ABC"}, {"Other", "Abc"}};
    ArgumentProcessor indices(lookup, {});
    check(indices.GetFeatureIndex("Name", names, -1) == 1 && indices.GetFeatureIndex("Other", names, 9) == 9 &&
          indices.GetFeatureIndex("Missing", names, 7) == 7, "feature first exact match and fallback");
    check(indices.GetCivicIndex("Name", names, -1) == 1 && indices.GetCivicIndex("Other", names, 9) == 9 &&
          indices.GetCivicIndex("Missing", names, 7) == 7, "civic first exact match and fallback");
    check(indices.GetYieldIndex("Name", names, -1) == 1 && indices.GetYieldIndex("Other", names, 9) == 9 &&
          indices.GetYieldIndex("Missing", names, 7) == 7, "yield exact match and fallback");
    check(indices.GetImprovementIndex("Name", names, -1) == 1 &&
          indices.GetImprovementIndex("Other", names, 3) == 3 &&
          indices.GetImprovementIndex("Missing", names, 5) == 5, "improvement exact match and fallback");
    const auto owner = std::make_shared<ModifierObject>(81);
    ModifierArguments args{{"Amount", "1.25", "Scale", "A", "B"}, {"Amount", "4"},
                           {"Text", "Test"}, {"Bad", "not numeric"}, {"Unknown", "-1", "Missing", "", ""}};
    ArgumentProcessor p(args, owner);
    int calls = 0;
    ArgumentFunction functions[]{{"Scale", true,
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
    ArgumentProcessor::Trim(text);
    check(text == "a b", "trim ends");
    std::vector<std::string> tokens{"start"};
    ArgumentProcessor::Tokenize(", ,1,, 2,\t,", tokens);
    check(tokens == std::vector<std::string>{"start", "", "1", "2", ""}, "trim after skipping commas");
    auto def = std::make_shared<SimpleModifierDefinition>();
    def->arguments = {{"List", ",1,foo,,.5, T ,  ,0", "double", "", ""}, {"Long", std::string(20, ',')}};
    for (int i = 0; i < 34; ++i) def->arguments.back().value += std::to_string(i) + ",";
    ArgumentFunction fn{"double", false, [](Id n, auto&, auto&, Id& result, const Object&) {
        result = n * 2;
        return true;
    }};
    ArgumentProcessor p(def, {});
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
        registered_functions();
        definitions();
        unit_index();
        lexical();
        scalars();
        arrays();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::ArgumentProcessor
// XP2 test 0x20dd310
void test_0x20dd310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20dd310";
}
// XP2 test 0x20e0c60
void test_0x20e0c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e0c60";
}
// XP2 test 0x2425220
void test_0x2425220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2425220";
}
// XP2 test 0x2426630
void test_0x2426630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2426630";
}
// XP2 test 0x2426740
void test_0x2426740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2426740";
}
// XP2 test 0x2427160
void test_0x2427160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2427160";
}
// XP2 test 0x242b740
void test_0x242b740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242b740";
}
// XP2 test 0x242d0d0
void test_0x242d0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242d0d0";
}
// XP2 test 0x242d740
void test_0x242d740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242d740";
}
// XP2 test 0x20dd760
void test_0x20dd760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20dd760";
}
// XP2 test 0x20dda00
void test_0x20dda00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20dda00";
}
// XP2 test 0x20de040
void test_0x20de040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20de040";
}
// XP2 test 0x20de200
void test_0x20de200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20de200";
}
// XP2 test 0x20de4a0
void test_0x20de4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20de4a0";
}
// XP2 test 0x20de760
void test_0x20de760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20de760";
}
// XP2 test 0x20deff0
void test_0x20deff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20deff0";
}
// XP2 test 0x20df220
void test_0x20df220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20df220";
}
// XP2 test 0x20df410
void test_0x20df410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20df410";
}
// XP2 test 0x20df860
void test_0x20df860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20df860";
}
// XP2 test 0x20dfa60
void test_0x20dfa60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20dfa60";
}
// XP2 test 0x20e09b0
void test_0x20e09b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e09b0";
}
// XP2 test 0x241f7b0
void test_0x241f7b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x241f7b0";
}
// XP2 test 0x2420120
void test_0x2420120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2420120";
}
// XP2 test 0x2420990
void test_0x2420990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2420990";
}
// XP2 test 0x24255e0
void test_0x24255e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24255e0";
}
// XP2 test 0x2425740
void test_0x2425740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2425740";
}
// XP2 test 0x2426380
void test_0x2426380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2426380";
}
// XP2 test 0x2427970
void test_0x2427970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2427970";
}
// XP2 test 0x2428190
void test_0x2428190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2428190";
}
// XP2 test 0x24299d0
void test_0x24299d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24299d0";
}
// XP2 test 0x242a170
void test_0x242a170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242a170";
}
// XP2 test 0x242aee0
void test_0x242aee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242aee0";
}
// XP2 test 0x242b0e0
void test_0x242b0e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242b0e0";
}
// XP2 test 0x242b8e0
void test_0x242b8e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242b8e0";
}
// XP2 test 0x242bc10
void test_0x242bc10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242bc10";
}
// XP2 test 0x242c090
void test_0x242c090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242c090";
}
// XP2 test 0x242c370
void test_0x242c370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242c370";
}
// XP2 test 0x242c5c0
void test_0x242c5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242c5c0";
}
// XP2 test 0x242c740
void test_0x242c740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242c740";
}
// XP2 test 0x242d4d0
void test_0x242d4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242d4d0";
}
// XP2 test 0x241fb30
void test_0x241fb30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x241fb30";
}
// XP2 test 0x241fca0
void test_0x241fca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x241fca0";
}
// XP2 test 0x24205b0
void test_0x24205b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24205b0";
}
// XP2 test 0x2420ac0
void test_0x2420ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2420ac0";
}
// XP2 test 0x2421c80
void test_0x2421c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2421c80";
}
// XP2 test 0x2422df0
void test_0x2422df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2422df0";
}
// XP2 test 0x2423fd0
void test_0x2423fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2423fd0";
}
// XP2 test 0x2426f40
void test_0x2426f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2426f40";
}
// XP2 test 0x242b9d0
void test_0x242b9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242b9d0";
}
#endif // XP2 scaffold
