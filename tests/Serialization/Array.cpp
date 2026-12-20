#include "Serialization/Array.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "Serialization/CultureStream.hpp"

#include <sstream>
#include <string_view>

void test_yield_index_serializer();

namespace {
using namespace Serialization;
using namespace std::literals;
using Fixed = FixedPointT<8>;
using Row = GameCore::Definition::Resource;
using Rows = GameCore::Definition::DefinitionCollectionWithTypeIndex<Row>;

void expect(bool result, const char* reason) {
    if (!result) throw std::runtime_error(reason);
}

Rows catalog() {
    Rows rows;
    for (auto [hash, index] : {std::pair{0xf0123456u, 1u}, std::pair{0x87654321u, 0u}}) {
        auto row = std::make_unique<Row>();
        row->hash = hash;
        row->collection_index = index;
        rows.push_back(std::move(row));
    }
    return rows;
}

void indexed() {
    const Rows rows = catalog();
    std::stringstream wire;
    short values[]{-3, 513};
    expect(WriteIndexHashArray(wire, values, rows), "write short");
    expect(wire.view() == "\2\0\0\0\x56\x34\x12\xf0\xfd\xff\x21\x43\x65\x87\1\2"sv,
           "write uses collection position, unsigned hash and two-byte payload");
    expect(ReadIndexHashArray(wire, values, rows) && values[0] == 513 && values[1] == -3,
           "read follows collection index");

    std::istringstream flags("\3\0\0\0\x21\x43\x65\x87\1\x11\x22\x33\x44\1"
                             "\x21\x43\x65\x87\0!"s);
    bool enabled[]{true, true};
    expect(ReadIndexHashArray(flags, enabled, rows) && !enabled[0] && enabled[1] && flags.get() == '!',
           "duplicate last wins, unknown consumed, missing untouched");
    std::istringstream floats("\1\0\0\0\0\0\0\0\0\0\x80\xbf"s);
    float f[]{0, 0};
    expect(ReadIndexHashArrayVersioned(floats, f, rows, -1, -1, 2.f) && f[0] == 0 && f[1] == -1,
           "version equality reads float with positional key");
    std::istringstream broken("\2\0\0\0\1\0\0\0\7\0\0\0\0\0\0\0\1"s);
    int ints[]{3, 4};
    try {
        ReadIndexHashArray(broken, ints, rows);
        throw std::logic_error("truncated element accepted");
    } catch (const std::runtime_error&) {
        expect(ints[0] == 7 && ints[1] == 4, "prior write preserved on failure");
    }
    std::stringstream empty;
    expect(WriteIndexHashArray<int>(empty, nullptr, Rows{}) && empty.view() == "\0\0\0\0"sv &&
           ReadIndexHashArray<int>(empty, nullptr, Rows{}), "empty arrays");
}

void nested() {
    using List = std::vector<int>;
    auto write = [](std::ostream& out, const List& list) {
        Simulation::MessageStream::Write(out, std::uint32_t(list.size()));
        for (int i : list) Simulation::MessageStream::Write(out, i);
    };
    auto read = [](std::istream& in, List& list) {
        std::uint32_t count;
        Simulation::MessageStream::Read(in, count);
        list.resize(count);
        for (int& i : list) Simulation::MessageStream::Read(in, i);
    };
    std::stringstream wire;
    List input[]{{-7, 42, 19}, {5, 17}};
    expect(WriteIndexHashArray(wire, input, catalog(), write), "nested arrays");
    wire.put('!');
    Rows destination;
    auto first = std::make_unique<Row>();
    first->hash = 0x87654321;
    first->collection_index = 0;
    destination.push_back(std::move(first));
    List value{1, 2, 3};
    expect(ReadIndexHashArray(wire, &value, destination, read) &&
           value == input[1] && wire.get() == '!', "discard full unknown list before reading known list");
}

void versioned() {
    auto rows = catalog();
    rows.m_Definitions[0]->collection_index = 2;
    std::istringstream untouched("!");
    bool flags[]{false, false, false};
    expect(ReadIndexHashArrayVersioned(untouched, flags, rows, -2, -1, -256) &&
           flags[0] && !flags[1] && flags[2], "signed threshold, int to bool, sparse indices");
    int ints[]{0, 7, 0};
    expect(ReadIndexHashArrayVersioned(untouched, ints, rows, 0, 1, true) &&
           ints[0] == 1 && ints[1] == 7 && ints[2] == 1, "bool to int");
    Fixed fixed[3]{};
    expect(ReadIndexHashArrayVersioned(untouched, fixed, rows, 1, 2, 0x01000001) &&
           fixed[0].raw == 256 && fixed[1].raw == 0 && fixed[2].raw == 256, "integer shift wraps");
    std::vector<int> lists[3], fallback{7, 5};
    auto read = [](std::istream&, std::vector<int>&) { throw std::logic_error("unexpected read"); };
    expect(ReadIndexHashArrayVersioned(untouched, lists, rows, 0, 1, fallback, read) &&
           lists[0] == fallback && lists[1].empty() && lists[2] == fallback && untouched.get() == '!',
           "copy lvalue fallback without consuming stream");
}

void fixed_point() {
    Fixed fixed[2]{Fixed::FromRaw(-257), Fixed::FromRaw(0x12345678)};
    std::stringstream wire;
    expect(&Write(wire, fixed[0]) == &wire && wire.view() == "\xff\xfe\xff\xff"sv, "signed raw field");
    expect(&Read(wire, fixed[1]) == &wire && fixed[1].raw == -257, "raw field read");
    std::stringstream indexed_wire;
    const auto rows = catalog();
    fixed[1].SetRaw(19);
    expect(WriteIndexHashArray(indexed_wire, fixed, rows) &&
           ReadIndexHashArrayVersioned(indexed_wire, fixed, rows, 3, 2, Fixed::FromRaw(5)) &&
           fixed[0].GetRaw() == 19 && fixed[1].GetRaw() == -257, "versioned Q8 fields");
    std::istringstream input("\2\0\0\0\1\0\0\0\2\0\0\0!"s);
    expect(ReadArrayVersioned(input, fixed, 2, 1, 2, Fixed::FromRaw(-3)) == 2 &&
           fixed[0].raw == -3 && fixed[1].raw == -3, "plain array default");
    expect(ReadArrayVersioned(input, fixed, 1, 2, 2, Fixed{}) == 2 &&
           fixed[0].raw == 1 && fixed[1].raw == -3 && input.get() == '!', "discard excess Q8");
}

void slots() {
    Simulation::Policies::Rules rules;
    rules.policies.resize(1);
    rules.policies[0].hash = 0x12345678;
    using Slot = Simulation::Policies::Slot;
    auto read = [&](std::istream& in, Slot& slot) { Simulation::Research::Stream::ReadSlot(in, rules, slot); };
    std::istringstream in("\2\0\0\0\x78\x56\x34\x12\5\0\0\0\xff\xff\xff\xff\6\0\0\0!"s);
    Slot slot{};
    expect(ReadArrayVersioned(in, &slot, 1, 1, 2, Slot{4, -1}, read) == 1 && slot == Slot{4, -1},
           "slot value fallback");
    expect(ReadArrayVersioned(in, &slot, 1, 2, 2, Slot{}, read) == 2 &&
           slot == Slot{5, 0} && in.get() == '!', "policy hash resolved and excess slot consumed");
}
} // namespace

int main() {
    indexed();
    nested();
    versioned();
    fixed_point();
    slots();
    test_yield_index_serializer();
}
