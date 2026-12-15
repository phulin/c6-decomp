#include "Serialization/PlayerPropertyStream.hpp"

#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerStream.hpp"
#include "ConstructionFixture.hpp"

#include <algorithm>
#include <bit>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Hash;
using init::Id;
using init::PlayerPart;
using init::PlayerPropertyStream;
using MessageStream::Read;
using MessageStream::Write;
using PlotYield::PropertyMap;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class Error = std::invalid_argument>
void reject(auto action) {
    try { action(); }
    catch (const Error&) { return; }
    throw std::runtime_error("property operation unexpectedly accepted");
}

std::string words(std::initializer_list<Hash> data) {
    std::string result;
    for (Hash value : data)
        for (int i = 0; i < 4; ++i) result += char(value >> (8 * i));
    return result;
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Player::Instance& player = game.players[0];
    std::set<const PropertyMap*> changes;
    PlayerPropertyStream codec{player};
    init::PlayerStream stream{config};
    GameCore::Player::Instance::Formations groups{0};
    GameCore::Player::Bonuses bonuses{player};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    unsigned listeners = 0;

    void Run(init::Step step, Id, Id) override {
        if (step == init::Step::listeners) ++listeners;
    }

    Fixture() {
        game.InitializePlayerManager();
        check(game.AllocateInstance(0) == &player, "player allocation");
        player.game = &game;
        player.dirty_properties = &changes;
        records.property_stream = &codec;
        gameplay.Initialize(745);
        map_rng.Initialize(854);
    }

    void no_draw() const {
        check(gameplay.seed == 745 && !gameplay.calls && !gameplay.resets &&
              map_rng.seed == 854 && !map_rng.calls && !map_rng.resets, "unexpected RNG changes");
    }
};

void scalars() {
    Fixture f;
    auto& value = f.player.EditDynamicProperties()[7];
    value = {10, 0xfedcba98765432ffULL, 0x05000000, std::make_shared<PropertyMap>()};
    value.modifiers = 1;
    value.SetValue(true);
    check(value.type == 10 && value.modifiers == 1 && !value.flags && !value.entries &&
          value.bits == 0xfedcba9876543201ULL, "bool payload replaces one byte");
    value.Set(false);
    check(value.type == 1 && !value.modifiers && value.bits == 0xfedcba9876543200ULL, "bool tag");
    value.SetValue(-19);
    check(value.type == 1 && value.bits == 0xfedcba98ffffffedULL, "signed low word");
    value.Set(-3);
    check(value.type == 2 && value.AsInt() == -3, "signed tag");
    value.SetValue(0x84561234u);
    check(value.type == 2 && value.bits == 0xfedcba9884561234ULL, "unsigned low word");
    value.Set(0xff00ff00u);
    check(value.type == 3 && value.AsUnsigned() == 0xff00ff00, "unsigned tag");
    value.SetValue(-0.0f);
    check(value.type == 3 && value.bits == 0xfedcba9880000000ULL, "negative zero bits");
    value.Set(std::bit_cast<float>(0x7fc00112u));
    check(value.type == 4 && value.bits == 0xfedcba987fc00112ULL, "NaN payload and float tag");
    value.SetValue(std::int64_t{-2});
    check(value.type == 4 && value.bits == UINT64_MAX - 1 && value.flags == 0x80000000, "signed wide");
    value.Set(std::int64_t{INT64_MIN});
    check(value.type == 20 && value.bits == 0x8000000000000000ULL, "signed wide tag");
    value.SetValue(std::uint64_t{0xa000000000000011ULL});
    check(value.type == 20 && value.flags == 0x80000000 && value.bits == 0xa000000000000011ULL, "unsigned wide");
    value.Set(std::uint64_t{UINT64_MAX});
    check(value.type == 21 && value.bits == UINT64_MAX, "unsigned wide tag");
    value.ClearValue();
    check(value.type == 21 && !value.flags && !value.bits, "payload clear preserves type");
    value.Clear();
    check(!value.type && !value.modifiers, "typed clear");
    f.no_draw();
}

void arrays() {
    Fixture f;
    auto& value = f.player.EditDynamicProperties()[1];
    value.SetValue(2, 3, "abcdef", 0x01000007);
    check(value.flags == 0x21000003 && value.ValueCount() == 3 && value.ValueSize() == 2 &&
          value.GetElementCount() == 3 && value.GetElementSize() == 2, "element count and stride");
    value.SetFlags(0x40000080);
    check(value.flags == 0x61000003, "only the top byte is ORed");
    reject([&] { value.SetValue(1, 0x1000000, "", 0); });
    reject([&] { value.SetValue(8, 2, "missing", 0); });
    check(value.bytes == "abcdef" && value.flags == 0x61000003, "invalid buffer leaves state");
    value.ClearValue();
    check(value.bytes.empty() && !value.element_size && !value.flags, "clear array metadata");
    value.SetValue(nullptr, 0);
    value.SetValue("", 0);
    check(!value.flags && value.bytes.empty(), "null and empty strings skipped");
    value.SetValue("abc", 0);
    check(value.flags == 0x21000004 && value.element_size == 1 && value.bytes == std::string("abc", 4)
          && !value.AsString(), "char buffer includes terminator, wrong tag rejected");
    value.SetValue("other", 0);
    value.Set("skipped");
    check(value.type == 5 && std::string(value.AsString()) == "abc", "owned payload is not replaced");
    value.Set(8);
    check(!value.AsString() && value.bytes.empty() && value.element_size == 0, "int replaces array");
    value.Set("");
    check(value.type == 5 && !value.AsString() && value.bits == 8, "empty changes type only");
    value.Set("x");
    check(value.bytes == std::string("x", 2) && !value.AsInt(), "string tag and non-scalar semantics");
    f.no_draw();
}

void archive() {
    Fixture f;
    auto& c = f.codec;
    auto& p = f.player;
    check(&p.GetDynamicProperties() == &p.properties && f.changes.empty(), "getter leaves archive alone");
    check(&c.Edit() == &p.properties && &p.EditDynamicProperties() == &p.properties &&
          f.changes.size() == 1 && f.changes.contains(&p.properties), "unique archive edit");
    p.properties[0x80000001].Set(std::int64_t{-2});
    p.properties[1].Set(-5);
    const auto raw = words({2, 1, 2, 0, 0, 0xfffffffb, 0x80000001, 20, 0x80000000, 0, 0xfffffffe, UINT32_MAX});
    std::stringstream saved, delta;
    c.Save(saved);
    c.SaveDelta(delta);
    check(saved.str() == raw && delta.str() == raw, "archive saves bare hashes in unsigned order");
    c.ClearDelta();
    check(f.changes.size() == 1 && p.properties.size() == 2, "variable clearDelta leaves owner bookkeeping");
    f.changes.clear();
    c.Reset();
    check(f.changes.empty() && p.properties.empty(), "reset bypasses edit");
    c.Load(saved);
    check(saved.peek() == EOF && p.properties.at(1).AsInt() == -5 &&
          p.properties.at(0x80000001).bits == UINT64_MAX - 1, "load full variable");
    p.properties[2].Set(8);
    c.LoadDelta(delta);
    check(delta.peek() == EOF && p.properties.size() == 2 && !p.properties.contains(2) &&
          f.changes.empty(), "loadDelta replaces without editing");
    std::istringstream discard(words({0}) + "!");
    c.DummyLoadDelta(discard);
    check(discard.get() == '!' && p.properties.size() == 2, "temporary delta discarded");
    std::istringstream short_data(raw.substr(0, raw.size() - 1));
    reject<std::runtime_error>([&] { c.DummyLoadDelta(short_data); });
    check(p.properties.at(0x80000001).bits == UINT64_MAX - 1, "dummy failure cannot overwrite player");
    std::istringstream short_count, short_value(raw.substr(0, 26));
    reject<std::runtime_error>([&] { c.Load(short_count); });
    check(p.properties.empty(), "map cleared before count");
    reject<std::runtime_error>([&] { c.LoadDelta(short_value); });
    check(p.properties.at(1).AsInt() == -5 && f.changes.empty(), "load preserves completed prefix");
    p.properties[1].flags = 0x10000000;
    reject([&] { c.Save(saved); });
    reject([&] { c.SaveDelta(delta); });
    p.dirty_properties = nullptr;
    check(&c.Edit() == &p.properties && f.changes.empty(), "edit without archive");
    f.no_draw();
}

void properties() {
    Fixture f;
    auto& c = f.codec;
    auto& map = f.player.properties;
    auto& group = map[12];
    group.type = 10;
    group.entries = std::make_shared<PropertyMap>();
    (*group.entries)[5].Set("ok");
    auto& numbers = map[20];
    numbers.type = 2;
    numbers.modifiers = 1;
    numbers.SetValue(4, 2, words({0xffffffff, 0x80000000}), 0x01000000);
    std::vector<std::string> names;
    c.names.find = [](Hash key) -> std::string {
        if (key == 12) return "root";
        if (key == 5) return std::string("a\0b", 3);
        return {};
    };
    c.names.register_key = [&](const char* name) { names.emplace_back(name); };
    const auto expected = words({0x80000001, 2, 12}) + std::string("\4\0root", 6) +
        words({10, 0x05000000, 0, 0x80000001, 1, 5}) + std::string("\1\0a", 3) +
        words({5, 0x21000003, 1}) + std::string("ok", 3) + words({20}) + std::string(2, '\0') +
        words({0x10002, 0x21000002, 4, UINT32_MAX, 0x80000000});
    std::stringstream data;
    c.WriteProperties(data);
    check(data.str() == expected && f.changes.empty(), "individual names, nested option propagation and arrays");
    data.put('!');
    c.ReadProperties(data);
    check(data.get() == '!' && f.changes.size() == 1 &&
          names == std::vector<std::string>{"root", "a"} &&
          map.at(12).AsMap()->at(5).bytes == std::string("ok", 3) &&
          map.at(20).modifiers == 1 && map.at(20).bytes == words({UINT32_MAX, 0x80000000}),
          "register nonempty names and retain numeric keys");
    for (std::size_t n = 0; n < expected.size(); ++n) {
        std::istringstream cut(expected.substr(0, n));
        reject<std::runtime_error>([&] { c.ReadProperties(cut); });
    }
    std::istringstream alternate(words({0x80000002, 1, 44, 5, 0x01000002, 1}) + std::string("z", 2));
    c.ReadProperties(alternate);
    check(map.at(44).flags == 0x21000002 && map.at(44).bytes == std::string("z", 2),
          "prefix low bit controls names and reader restores array flag");
    // A list carries an unkeyed sequence of typed variants. One benchmark
    // mod list owns its child map and the other uses a borrowed map flag.
    const auto list = words({1, 4, 11, 0x11000000, 0, 2,
                             10, 0x04000000, 0, 1, 13, 5, 0, 1, 0,
                             10, 0x05000000, 0, 1, 14, 5, 0x20000000, 0, 0});
    std::istringstream items(list);
    c.ReadProperties(items);
    const auto& children = *map.at(4).entries;
    check(children.size() == 2 && children.at(0).AsMap()->at(13).element_size == 1 &&
          children.at(1).AsMap()->at(14).flags == 0x20000000, "ordered list and empty string forms");
    std::ostringstream encoded;
    MessageStream::WriteProperties(encoded, map, MessageStream::PropertyKeys::hashes);
    check(encoded.str() == list, "list and map flags survive a round trip");
    for (std::size_t n = 0; n < list.size(); ++n) {
        std::istringstream cut(list.substr(0, n));
        reject<std::runtime_error>([&] { c.ReadProperties(cut); });
    }
    for (const auto& payload : {words({11, 0x10000000, 0}), words({2, 0x21ffffff, 0xffffffff}),
                               words({0x20002, 0, 0}), words({4, 0x21000004, 8})}) {
        std::istringstream bad(words({1, 4}) + payload);
        reject([&] { c.ReadProperties(bad); });
    }
    map.clear();
    std::ostringstream empty;
    c.WriteProperties(empty);
    check(empty.str() == words({0}), "empty count omits prefix");
    auto* current = &map;
    for (int i = 0; i < 65; ++i) {
        auto& child = (*current)[0];
        child.type = 10;
        child.entries = std::make_shared<PropertyMap>();
        current = child.entries.get();
    }
    std::stringstream deep;
    reject([&] { c.WriteProperties(deep); });
    reject<std::runtime_error>([&] { c.ReadProperties(deep); });
    f.no_draw();
}

void player_body() {
    for (bool ever : {false, true}) {
        Fixture f;
        auto& p = f.player;
        p.ever_alive = ever;
        p.properties[19].Set(-7);
        p.opposing_damage = {5, -1};
        p.co2_reductions = {8, 3, 4, -1};
        f.codec.names.find = [](Hash) { return "key"; };
        auto writer = [](PlayerPart part, std::ostream& out, const auto&) {
            if (part == PlayerPart::properties) return false;
            Write(out, part);
            return true;
        };
        auto reader = [](PlayerPart part, std::istream& in, auto&) {
            PlayerPart marker;
            Read(in, marker);
            return part != PlayerPart::properties && part == marker;
        };
        std::ostringstream out;
        f.stream.WritePlayer(out, p, f.records, writer);
        const auto map = words({0x80000001, 1, 19}) + std::string("\3\0key", 5) + words({2, 0, 0, 0xfffffff9});
        const auto tail = map + words({0, 0, 0, 0, 2, 5, 0xffffffff});
        check(out.str().ends_with(tail) && f.changes.empty(), "named map before trailing player lists");
        const auto start = out.str().size() - tail.size();
        if (ever) check(out.str().substr(start - 20, 20) == words({4, 8, 3, 4, 0xffffffff}),
                        "participant emissions before properties");
        p.properties.clear();
        p.opposing_damage.clear();
        p.ever_alive = !ever;
        std::string registered;
        f.codec.names.register_key = [&](const char* key) {
            check(f.changes.contains(&p.properties) && p.properties.empty() &&
                  p.opposing_damage.empty() && !f.listeners, "edit before registration before member");
            registered = key;
        };
        std::istringstream in(out.str() + "!");
        f.stream.ReadPlayer(in, p, f.records, reader);
        check(registered == "key" && p.properties.at(19).AsInt() == -7 &&
              p.opposing_damage == std::vector<Id>{5, -1} && p.ever_alive == ever &&
              in.get() == '!' && f.listeners == 1, "player properties restored before listeners");
        f.listeners = 0;
        f.changes.clear();
        p.opposing_damage.clear();
        std::istringstream truncated(out.str().substr(0, start + map.size() - 1));
        reject<std::runtime_error>([&] { f.stream.ReadPlayer(truncated, p, f.records, reader); });
        check(f.changes.contains(&p.properties) && p.opposing_damage.empty() && !f.listeners,
              "truncated property stops player tail after edit");
        PlayerPropertyStream other{f.game.players[1]};
        f.records.property_stream = &other;
        std::istringstream mismatch(out.str());
        std::ostringstream bad;
        reject([&] { f.stream.WritePlayer(bad, p, f.records, writer); });
        reject([&] { f.stream.ReadPlayer(mismatch, p, f.records, reader); });
        check(bad.str().empty() && mismatch.tellg() == 0, "foreign property binding rejected before prefix");
        f.no_draw();
    }
}

// The offline driver supplies the table keys and the remaining Player bytes
// after the last participant component. Earlier fields use a synthetic prefix.
void archived() {
    auto keys = [] {
        Hash count;
        Read(std::cin, count);
        check(count <= 1024, "unexpected test catalog");
        std::vector<Hash> rows(count);
        for (auto& row : rows) Read(std::cin, row);
        return rows;
    };
    const auto agendas = keys(), projects = keys(), improvements = keys();
    for (int i = 0; i < 43; ++i) {
        Fixture f;
        auto& p = f.player;
        p.ever_alive = true;
        f.stream.agendas = agendas;
        f.stream.projects.rows = projects;
        f.stream.improvements = improvements;
        p.allowed_projects.resize(projects.size());
        p.hut_replacements.resize(improvements.size());
        auto save = [&] {
            std::ostringstream out;
            std::size_t boundary = 0;
            f.stream.WritePlayer(out, p, f.records, [&](PlayerPart part, auto& wire, const auto&) {
                if (part == PlayerPart::behavior_trees) boundary = wire.tellp();
                return part != PlayerPart::properties;
            });
            check(boundary != 0, "missing tail boundary");
            return std::pair{out.str().substr(0, boundary), out.str().substr(boundary)};
        };
        auto prefix = save().first;
        Hash n;
        Read(std::cin, n);
        check(n <= 1024, "unexpected archived tail size");
        std::string tail(n, '\0');
        check(bool(std::cin.read(tail.data(), n)), "truncated test fixture");
        p.properties[7].Set(11);
        f.changes.clear();
        std::istringstream input(prefix + tail);
        f.stream.ReadPlayer(input, p, f.records, [](PlayerPart part, auto&, auto&) {
            return part != PlayerPart::properties;
        });
        check(input.peek() == EOF && p.properties.empty() && f.changes.contains(&p.properties),
              "archived property map replaces live value");
        const auto bytes = save().second;
        if (bytes != tail) {
            const auto mismatch = std::mismatch(bytes.begin(), bytes.end(), tail.begin(), tail.end());
            throw std::runtime_error("archived player tail mismatch, row " + std::to_string(i) +
                                     " byte " + std::to_string(mismatch.first - bytes.begin()));
        }
        std::cout << bytes;
        f.no_draw();
    }
    check(std::cin.peek() == EOF, "trailing archive bytes");
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--archive") archived();
        else {
            scalars();
            arrays();
            archive();
            properties();
            player_body();
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
