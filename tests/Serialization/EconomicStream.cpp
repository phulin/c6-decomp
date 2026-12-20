#include "GameCore/AI/ValueManager.hpp"
#include "Serialization/EconomicStream.hpp"
#include "PlotRows.hpp"
#include "Serialization/StringStream.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace Simulation;
using namespace Simulation::Monopolies;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

std::string words(std::initializer_list<Hash> values) {
    std::string result;
    for (Hash value : values)
        for (unsigned shift = 0; shift < 32; shift += 8)
            result.push_back(static_cast<char>(value >> shift));
    return result;
}

void strings() {
    using namespace MessageStream;
    for (const auto& text : {std::string{}, std::string("a\0b", 3), std::string(2048, 'x'), std::string(2049, 'y')}) {
        std::ostringstream out;
        WriteString(out, text);
        check(out.str() == words({Hash(text.size())}) + text, "byte count without terminator");
        std::istringstream in(out.str() + "!");
        std::string target = "previous";
        ReadString(in, target);
        check(in.get() == '!' && target == (text.empty() ? "previous" : text), "short and long assignments");
    }
    std::istringstream truncated(words({4}) + "bad");
    std::string old = "original";
    try {
        ReadString(truncated, old);
    } catch (const std::runtime_error&) {
        check(old == "original", "incomplete string leaves name untouched");
        return;
    }
    throw std::runtime_error("accepted short name");
}

constexpr Hash first = 0x98765432, second = 0x12345678;
const auto summary = words({2, 1, 7});
const auto industry = words({2, 0, first}) + '\1';
const auto corporation = words({2, 1, second}) + '\0' + words({15, 8, 4}) + "Blue";

void records(const Archive& archive) {
    std::istringstream in(summary + industry + corporation + "!");
    GameCore::Game::Economic::ResourceMonopolySummary s;
    GameCore::Game::Economic::PlayerIndustry b;
    GameCore::Game::Economic::PlayerCorporation c;
    archive.ReadSummary(in, s);
    archive.ReadIndustry(in, b);
    archive.ReadCorporation(in, c);
    check(s.player == 1 && s.count == 7 && b.player == 0 && b.resource == 0 && b.deactivated,
          "summary and industry fields");
    check(c.player == 1 && c.resource == 1 && !c.deactivated && c.location == PlotCoord{15, 8} &&
          c.name == "Blue" && in.get() == '!', "corporation fields");
    std::ostringstream out;
    archive.WriteSummary(out, s);
    archive.WriteIndustry(out, b);
    archive.WriteCorporation(out, c);
    check(out.str() == summary + industry + corporation, "version two bytes");
    std::istringstream previous(words({1, UINT32_MAX, 5, 1, 2, second, 1, 3, 0xaabbccdd}) + "!");
    c.deactivated = true;
    archive.ReadSummary(previous, s);
    archive.ReadIndustry(previous, b);
    archive.ReadCorporation(previous, c);
    check(s.player == -1 && s.count == 5 && b.player == 2 && b.resource == 1 && !b.deactivated,
          "earlier fields and inactive flag default");
    check(c.player == 3 && c.resource == -1 && !c.deactivated && c.location == PlotCoord::Default() &&
          c.name.empty() && previous.get() == '!', "unknown resource hash and old corporation defaults");
}

void sequences(const Archive& archive) {
    const auto counts = words({3, 0, 2, 4, 7, 1, UINT32_MAX});
    const auto summaries = words({1}) + summary;
    const auto industries = words({1}) + industry;
    const auto corporations = words({1}) + corporation;
    const auto body = counts + summaries + industries + corporations;
    Archive::Counts matrix{{42}};
    std::vector<GameCore::Game::Economic::ResourceMonopolySummary> s(2);
    std::vector<GameCore::Game::Economic::PlayerIndustry> b(2);
    std::vector<GameCore::Game::Economic::PlayerCorporation> c(2);
    std::istringstream in(body + "!");
    archive.ReadCounts(in, matrix);
    archive.ReadSummaries(in, s);
    archive.ReadIndustries(in, b);
    archive.ReadCorporations(in, c);
    check(matrix == Archive::Counts{{}, {4, 7}, {-1}} && s.size() == 1 && s[0].count == 7 &&
          b.size() == 1 && b[0].deactivated && c.size() == 1 && c[0].name == "Blue" && in.get() == '!',
          "replace each sequence in order");
    std::ostringstream out;
    archive.WriteCounts(out, matrix);
    archive.WriteSummaries(out, s);
    archive.WriteIndustries(out, b);
    archive.WriteCorporations(out, c);
    check(out.str() == body, "nested lengths and record ordering");
}

void manager(const Archive& archive) {
    GameCore::Game::Economic::Manager manager;
    manager.map_resources = {8, 9};
    manager.industries.emplace_back(2, 1);
    const auto body = words({2, 2, 2, 1, 0, 2, 0, 7, 2, 2, UINT32_MAX, 0}) + summary +
                      words({1}) + industry + words({1}) + corporation;
    std::istringstream in(body + "!");
    archive.ReadManager(in, manager);
    check(in.get() == '!' && manager.GetNumControlledResources(1, 1) == 7 &&
          manager.GetResourceMonopolyPlayer(1) == 1 && manager.HasIndustryOf(0, 0) &&
          !manager.HasIndustryOf(2, 1) && manager.GetCorporationName(1, 1) == "Blue" &&
          manager.map_resources == std::vector<Int>{8, 9}, "live economic queries and retained map cache");
    std::ostringstream out;
    archive.WriteManager(out, manager);
    check(out.str() == body, "map totals omitted from manager stream");
    std::istringstream empty(words({1, 0, 0, 0, 0}));
    archive.ReadManager(empty, manager);
    Archive::Counts matrix;
    manager.GetPlayerControlledResources(matrix);
    check(matrix.empty() && manager.industries.empty() && manager.corporations.empty() &&
          manager.GetResourceMonopolyPlayer(1) == -1, "empty sequences clear prior state");
}

void captured(const Archive& archive) {
    GameCore::Game::Economic::Manager live;
    archive.ReadManager(std::cin, live);
    check(std::cin.peek() == std::char_traits<char>::eof(), "wrong captured record length");
    Archive::Counts matrix;
    live.GetPlayerControlledResources(matrix);
    std::vector<GameCore::Game::Economic::ResourceMonopolySummary> summaries;
    live.GetResourceMonopolies(summaries);
    check(matrix == Archive::Counts(64, std::vector<Int>(52)) && summaries.size() == 52 &&
          live.industries.empty() && live.corporations.empty(), "inactive XP2 component dimensions");
    for (const auto& summary : summaries)
        check(summary.player == -1 && summary.count == 0, "inactive XP2 resource claim");
    archive.WriteManager(std::cout, live);
}
} // namespace

int main(int argc, char** argv) {
    try {
        GameCore::AI::ValueManager definitions{{0, 1, 2, 3, 4, 5}};
        definitions.resources = PlotRows::resources({{first, 0, "A"}, {second, 0, "B"}});
        const Simulation::TradeOperations::Resources table{definitions};
        const Simulation::Monopolies::Archive archive{table};
        if (argc == 2 && std::string_view(argv[1]) == "--captured") {
            captured(archive);
            return 0;
        }
        strings();
        records(archive);
        sequences(archive);
        manager(archive);
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
