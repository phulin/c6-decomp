#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameEffects/LexicalConversion/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"

#include <cassert>
#include <stdexcept>

using namespace GameEffects;

int main() {
    using namespace LexicalConversion;
    assert(GetLexicalType("") == LexicalType::Null);
    assert(GetLexicalType("nuLLable") == LexicalType::Null);
    assert(GetLexicalType("-") == LexicalType::Integer);
    assert(GetLexicalType("-.5") == LexicalType::Real);
    for (const char* bad : {"+2", "2.", "2.3.4", "1e2", " 4"})
        assert(GetLexicalType(bad) == LexicalType::Text);

    ArgumentNumeric value(-3);
    assert(value.GetRaw() == -768 && value.AsInt() == -3);
    assert(!ArgumentProcessor::Parse("NULL", value) && value.AsInt() == -3);
    try {
        ArgumentProcessor::Parse("-", value);
        assert(false);
    } catch (const std::invalid_argument&) {
        assert(value.AsInt() == -3);
    }
    assert(ArgumentProcessor::Parse("-.1", value));
    assert(value.GetRaw() == -26 && value.AsInt() == -1);
    assert(ArgumentProcessor::Parse("16777217", value) && value.GetRaw() == 0);

    ArgumentDefinition empty;
    assert(empty == ArgumentDefinition("", ""));
    ArgumentDefinition amount("Amount", "-1.25", "Unknown", "X", "Y");
    auto changed = amount;
    changed.SecondExtra.clear();
    assert(!(amount == changed));
    ArgumentList arguments{amount, {"Amount", "20"}, {"Flag", "true"}, {"Bad", "bad"},
                           {"Flags", " 0, Foo, 1x,, yes, true "}, {"Numbers", " 8, bad, , -.5 "}};
    ArgumentProcessor processor(arguments, {});
    bool flag = true;
    assert(!processor.GetArgumentDependencies("Missing", flag) && flag);
    assert(processor.GetArgumentDependencies("Amount", flag) && !flag);
    assert(processor.TryGetValue("Flag", flag) && flag);
    assert(!processor.TryGetValue("Bad", flag) && flag);
    assert(processor.GetBooleanValue("Flag", false));
    assert(processor.GetBooleanValue("Bad", true));
    assert(processor.GetNumericValue("Amount", 9).AsInt() == -2);
    assert(processor.GetNumericValue("amount", 9).AsInt() == 9);
    assert(processor.TryGetValue("Amount", value) && value.GetRaw() == -320);
    assert(!processor.TryGetValue("Bad", value) && value.GetRaw() == -320);
    assert(processor.GetStringValue("Amount", "fallback") == "-1.25");
    assert(processor.GetStringValue("Missing", nullptr).empty());
    assert(processor.GetStringValue("Missing", std::string("Y")) == "Y");

    // A shared prefix alone is not a match in XP2's EASTL string view.
    eastl::basic_string_view<char> name("xFlags+", 7);
    name.remove_prefix(1);
    name.remove_suffix(1);
    assert(name.size() == 5 && name.compare("Flags") == 0);
    assert(name.compare("Flag") > 0 && name.compare("Flags2") < 0);
    assert(name.substr(0, 4).compare("Flag") == 0);
    assert(name.find_first_of(eastl::basic_string_view<char>("s")) == 4);

    std::array<bool, 32> flags{};
    assert(processor.GetBooleanValues("Flags", flags) == flags.begin() + 4);
    assert(!flags[0] && !flags[1] && flags[2] && flags[3]);

    std::array<ArgumentNumeric, 32> numbers;
    assert(processor.GetNumericValues("Numbers", numbers) == numbers.begin() + 2);
    assert(numbers[0].AsInt() == 8 && numbers[1].GetRaw() == -128);
    std::array<std::string, 32> strings;
    assert(processor.GetStringValues("Numbers", strings) == strings.begin() + 4);
    assert(strings[0] == "8" && strings[2].empty() && strings[3] == "-.5");

    const std::string longToken(40, 'x');
    ArgumentList padded{{"Tokens", "\t\r\n, \x80\xff ,\v" + longToken + "\f "}};
    ArgumentProcessor trimmed(padded, {});
    assert(trimmed.GetStringValues("Tokens", strings) == strings.begin() + 3);
    assert(strings[0].empty() && strings[1] == "\x80\xff" && strings[2] == longToken);

    // XP2 accepts exactly 32 results. Invalid parses consume no output slot.
    std::string items = "1";
    for (std::size_t i = 1; i < strings.size(); ++i) items += ",1";
    ArgumentList fullList{{"Values", items}, {"Mixed", "bad," + items}};
    ArgumentProcessor full(fullList, {});
    assert(full.GetBooleanValues("Mixed", flags) == flags.end());
    assert(full.GetNumericValues("Mixed", numbers) == numbers.end());
    assert(full.GetStringValues("Values", strings) == strings.end());
    for (std::size_t i = 0; i < strings.size(); ++i) {
        assert(flags[i] && numbers[i].AsInt() == 1 && strings[i] == "1");
    }
}
