#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include <algorithm>
#include "Serialization/PlayerQuestsStream.hpp"
#include "Simulation/TurnUnit.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace Simulation;
namespace init = Simulation::Initialization;
using init::Hash;
using init::Id;
using Values = std::vector<Id>;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class Error, class F>
void reject(F call) {
    try { call(); }
    catch (const Error&) { return; }
    throw std::runtime_error("unexpectedly accepted stream");
}

std::string words(std::initializer_list<Hash> values) {
    std::string bytes;
    for (auto word : values)
        for (unsigned bit = 0; bit < 32; bit += 8) bytes.push_back(static_cast<char>(word >> bit));
    return bytes;
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Player::Quests state;
    Influence::Player owner{0, true, Influence::CivilizationLevel{true, false}};
    init::PlayerQuestsStream quest{state, game, owner};
    GameCore::Player::Improvements& plots = builder.players[0];
    init::PlayerImprovementsStream improvements{plots};

    Fixture() {
        gameplay.Initialize(789);
        game.InitializePlayerManager();
        plots.Initialize(game.AllocateInstance(0));
    }
    void no_draw() const {
        check(gameplay.seed == 789 && !gameplay.calls && !gameplay.resets, "unexpected gameplay draw");
    }
};

void quests_owner() {
    Fixture f;
    auto& p = f.game.players[0];
    auto& s = f.quest;
    check(!p.GetQuests() && s.GetPlayer(0) == &p && !s.GetPlayer(1), "missing component or player");
    std::ostringstream empty;
    s.WriteQuests(empty);
    check(empty.str() == words({1, UINT32_MAX}), "null parent sentinel");
    Influence::Player prior{8};
    f.state.Initialize(prior, true);
    std::ostringstream other;
    s.WriteQuests(other);
    check(other.str() == words({1, 8}), "writer reads the live parent");
    other.setstate(std::ios::badbit);
    reject<std::runtime_error>([&] { s.WriteQuests(other); });
    p.ever_alive = true;
    std::istringstream in(words({99, 0, 1, 0}) + 'x');
    s.ReadQuests(in);
    check(f.state.influence == &f.owner && f.state.m_syncArchive.GetID() == 0x1e0000 && f.state.CanCompleteQuests(),
          "initialize with participant and live influence view, ignoring version");
    p.ever_alive = false;
    s.ReadQuests(in);
    check(in.get() == 'x' && f.state.m_syncArchive.GetID() == UINT32_MAX && f.state.influence == &f.owner,
          "nonparticipant disables archive even for a living influence view");
    f.state.Initialize(prior, true);
    for (Hash id : {UINT32_MAX, 2u, 65u}) {
        std::istringstream bad(words({1, id}));
        reject<std::invalid_argument>([&] { s.ReadQuests(bad); });
    }
    f.owner.id = 1;
    std::istringstream missing(words({1, 1}));
    reject<std::invalid_argument>([&] { s.ReadQuests(missing); });
    f.owner.id = 0;
    for (std::size_t n = 0; n < 8; ++n) {
        std::istringstream short_wire(words({1, 0}).substr(0, n));
        reject<std::runtime_error>([&] { s.ReadQuests(short_wire); });
    }
    check(f.state.influence == &prior && f.state.m_syncArchive.GetID() == 0x1e0008, "failed read preserves parent");
    f.no_draw();
}

void sequences() {
    Fixture f;
    auto& s = f.improvements;
    Values plots{7, -1, 7, INT32_MIN};
    std::stringstream wire;
    s.WritePlots(wire, plots);
    s.WritePlots(wire, {});
    check(wire.str() == words({4, 7, UINT32_MAX, 7, 0x80000000, 0}), "unsigned count, signed entries");
    GameCore::Player::Improvements::PlotList decoded;
    decoded.assign(2, 8);
    s.ReadPlots(wire, decoded);
    check(std::ranges::equal(decoded, plots), "duplicates and order");
    s.ReadPlots(wire, decoded);
    check(decoded.empty() && wire.peek() == EOF, "zero replaces existing list");
    decoded.push_back(8);
    reject<std::runtime_error>([&] { s.ReadPlots(wire, decoded); });
    check(decoded.empty(), "clear precedes count");
    reject<std::runtime_error>([&] { s.WritePlots(wire, plots); });
    std::istringstream hostile(words({UINT32_MAX, 53}));
    reject<std::runtime_error>([&] { s.ReadPlots(hostile, decoded); });
    check(decoded.size() == 2 && decoded.front() == 53, "append before reading each plot");
    f.no_draw();
}

void improvement_state() {
    Fixture f;
    auto& s = f.improvements;
    auto& p = s.state;
    const Values expected{7, -1, 7, 3};
    const auto bytes = words({1, 4, 7, UINT32_MAX, 7, 3, 0xfedcba98});
    p.allowed = {2};
    p.EditPlots().assign(1, 12);
    std::istringstream wire(words({0}) + bytes.substr(4) + '!');
    s.ReadImprovements(wire);
    check(std::ranges::equal(p.Plots(), expected) && p.ArraySize() == 0xfedcba98 && wire.get() == '!',
          "independent size word and ignored version");
    check(p.allowed.contains(2) && p.m_syncArchive.GetID() == 0x2a0000 && p.m_pPlayer.get() == &f.game.players[0],
          "no reinitialization or definition changes");
    check(p.OwnsImprovementAtPlot(-1) && p.OwnsImprovementAtPlot(3) && !p.OwnsImprovementAtPlot(12) &&
          p.GetImprovementPlotListSize() == 4, "query uses saved list including negative entries");
    std::ostringstream out;
    s.WriteImprovements(out);
    check(out.str() == bytes, "writer emits version one and preserves the separate word");
    out.setstate(std::ios::badbit);
    reject<std::runtime_error>([&] { s.WriteImprovements(out); });
    p.RemoveImprovement(7);
    p.AddImprovement(3);
    p.AddImprovement(9);
    check(std::ranges::equal(p.Plots(), Values{-1, 3, 9}) && p.ArraySize() == 0xfedcba98,
          "post-load editing leaves size word intact");
    p.Uninitialize();
    check(p.m_syncArchive.GetID() == UINT32_MAX && p.m_pPlayer.get() == &f.game.players[0] && p.GetImprovementPlotListSize() == 3 &&
          p.ArraySize() == 0xfedcba98, "uninitialize only disables archive");
    p.Uninitialize();
    for (std::size_t n = 0; n < bytes.size(); ++n) {
        p.EditPlots().assign(1, 12);
        p.EditArraySize() = 99;
        std::istringstream short_wire(bytes.substr(0, n));
        reject<std::runtime_error>([&] { s.ReadImprovements(short_wire); });
        check(p.ArraySize() == 99, "truncated word leaves old size");
        if (n < 4) check(std::ranges::equal(p.Plots(), Values{12}), "version before replacement");
        else if (n < 8) check(p.Plots().empty(), "clear before count");
        else if (n >= 24) check(std::ranges::equal(p.Plots(), expected), "list written before trailing word");
    }
    std::istringstream zero(words({1, 0, 11}));
    s.ReadImprovements(zero);
    check(!p.GetImprovementPlotListSize() && !p.OwnsImprovementAtPlot(0) && p.ArraySize() == 11,
          "empty list can have nonzero independent word");
    f.no_draw();
}

void player_body() {
    Fixture f;
    auto& p = f.game.players[0];
    CityTransfer::World world{f.cities};
    CityTransfer::Player source{world, 0};
    CityTransfer::Roster roster{source};
    GameCore::ObjectPairing::Manager pairs;
    ImprovementCapture capture{0, true, f.map, pairs};
    roster.manager.improvements = &capture;
    capture.improvements = &f.plots;
    f.plots.AddImprovement(52);
    check(f.game.InitializePlayerInstance(0, -1) && f.plots.Plots().empty() &&
          f.plots.m_syncArchive.GetID() == 0x2a0000, "player initializes live improvement state");
    auto& grants = roster.grants;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, grants.techs, grants.treasury, f.culture, grants.culture, influence, resources};
    roster.manager.upkeep = &upkeep;
    upkeep.quests = &f.state;
    f.state.Initialize(f.owner, true);
    check(p.GetQuests() == &f.state && p.EditQuests() == &f.state, "shared quest view");
    init::PlayerStream stream{f.config};
    GameCore::Player::Bonuses bonuses{p};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{grants.movement.formations, goodies, bonuses};
    records.quests_stream = &f.quest;
    records.improvements_stream = &f.improvements;
    using Part = init::PlayerPart;
    auto write = [](Part part, auto& out, const auto&) {
        MessageStream::Write(out, part);
        return part != Part::quests && part != Part::improvements;
    };
    f.plots.AddImprovement(7);
    f.plots.AddImprovement(8);
    f.plots.EditArraySize() = 96;
    std::stringstream wire;
    stream.WritePlayer(wire, p, records, write);
    p.ever_alive = false;
    f.state.Uninitialize();
    f.state.influence = nullptr;
    f.plots.Reset();
    stream.ReadPlayer(wire, p, records, [&](Part part, auto& in, auto&) {
        Part marker;
        MessageStream::Read(in, marker);
        if (part == Part::influence) check(!f.state.influence, "quest load too early");
        if (part == Part::wmds)
            check(f.state.m_syncArchive.GetID() == 0x1e0000 && f.plots.Plots().empty(), "component order");
        if (part == Part::governors) check(f.plots.ArraySize() == 96, "improvements loaded late");
        return part == marker && part != Part::quests && part != Part::improvements;
    });
    check(wire.peek() == EOF && p.GetQuests()->CanCompleteQuests() &&
          p.GetImprovements()->GetImprovementPlots().data() == f.plots.Plots().data(),
          "live manager views after player read");
    Simulation::Movement::Unit enemy;
    enemy.combat = 20;
    Combat::MeleeUnit health;
    health.owner = 3;
    SkipTurn::Operations orders;
    TurnUnit unit{enemy, health, orders};
    capture.at_war = [](Id owner) { return owner == 3; };
    capture.definitions[4] = {true, true};
    auto& site = capture.plots[7];
    site.type = 4;
    site.improvement_owner = 0;
    site.layer_zero = {&unit};
    capture.set_improvement = [&](PlotCoord, Id type, Id, Id, bool) {
        if (type == -1) f.plots.RemoveImprovement(7);
    };
    check(capture.IsOccupiedByEnemy(7) && capture.GetOccupyingPlayer(7) == 3, "loaded occupation");
    capture.ExecuteImprovementCaptures();
    check(site.improvement_owner == 3 && !capture.IsOccupiedByEnemy(7) &&
          capture.GetOccupyingPlayer(7) == -1 && std::ranges::equal(f.plots.Plots(), Values{8}), "capture uses live list");

    std::stringstream bad;
    GameCore::Player::Quests different;
    upkeep.quests = &different;
    reject<std::invalid_argument>([&] { stream.WritePlayer(bad, p, records, write); });
    upkeep.quests = &f.state;
    capture.improvements = nullptr;
    reject<std::invalid_argument>([&] { stream.ReadPlayer(bad, p, records, {}); });
    capture.improvements = &f.plots;
    check(bad.good() && bad.str().empty(), "foreign bindings rejected before I/O");
    roster.manager.upkeep = nullptr;
    p.Reset();
    check(f.plots.Plots().empty() && !f.plots.ArraySize(), "player reset clears both fields");
    f.game.UninitializePlayerInstance(0);
    check(f.plots.m_syncArchive.GetID() == UINT32_MAX, "player shutdown detaches improvement archive");
    f.no_draw();
}

void archived() {
    Fixture f;
    while (std::cin.peek() != EOF) {
        Id id;
        MessageStream::Read(std::cin, id);
        auto& player = *f.game.AllocateInstance(id);
        MessageStream::Read(std::cin, player.ever_alive);
        f.owner.id = id;
        f.plots.Initialize(&player);
        f.quest.ReadQuests(std::cin);
        f.improvements.ReadImprovements(std::cin);
        const Hash archive = player.ever_alive ? (0x1e0000u | Hash(id)) : UINT32_MAX;
        check(&f.state.GetPlayer() == &player && f.state.influence == &f.owner && f.state.m_syncArchive.GetID() == archive &&
              &f.plots.GetPlayer() == &player, "archived player prefix and component parents");
        f.quest.WriteQuests(std::cout);
        f.improvements.WriteImprovements(std::cout);
    }
    f.no_draw();
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") {
        archived();
        return 0;
    }
    quests_owner();
    sequences();
    improvement_state();
    player_body();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
