#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "KnowledgeCatalogs.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Serialization/CivKnowledgeStream.hpp"
#include "Serialization/PlayerStream.hpp"
#include "Serialization/TargetsStream.hpp"
#include "Simulation/Movement/Relations.hpp"

#include <iostream>
#include <sstream>

namespace GameCore::AI {
struct TargetsTest {
    static bool pending(const Targets& t) { return t.newWarStarted(); }
    static bool camps(const Targets& t) { return t.m_prioritizeUnits == &Targets::PrioritizeUnitsNearCamps; }
    static bool registered(const Targets& t, int owner) {
        const Player::ComponentID key(PlayerTypes(owner), 0, Player::ComponentID::AI_TARGETS);
        const auto& fields = t.m_syncArchive.variables;
        return t.m_syncArchive.GetID() == key.GetBits() && fields.at(3).dirty && fields.at(4).dirty;
    }
    static bool cleanLoad(const Targets& t) {
        const auto& fields = t.m_syncArchive.variables;
        return !fields.at(0).dirty && !fields.at(1).dirty && !fields.at(5).dirty;
    }
};
} // namespace GameCore::AI

namespace {
using namespace GameCore;
namespace init = Simulation::Initialization;
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using AI::TargetsTest;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void reject(auto action) {
    try { action(); }
    catch (const std::logic_error&) { return; }
    catch (const std::runtime_error&) { return; }
    throw std::runtime_error("accepted malformed Targets record");
}

struct World : Simulation::Test::ConstructionFixture {
    Simulation::Test::DefinitionContext active{game};
    Map::Instance live{map, world};
    Simulation::DistrictConstruction::World sites{world, {}};
    Formation::Instance formation;
    Rules::Players::Shared::Instance placement{map, formation, grants.State(0).movement.units, 0, 0};
    Simulation::CityRangeAttack::DistrictStrength strength{grants, placement};
    Simulation::Movement::Relations relations{2, {-1}};

    World() {
        active.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
        game.InitializePlayerManager();
        game.grants = &grants;
        game.map_instance = &live;
        game.visibility = &live.EditPlayerVisibility();
        gameplay.Initialize(7157);
    }
};

struct Fixture : World {
    AI::Targets targets;

    Player::Instance& bind(int id, unsigned level) {
        config.slots.at(id).level = level;
        auto& player = *game.AllocateInstance(id);
        player.game = &game;
        player.ever_alive = true;
        player.player_signals = std::make_unique<Player::Signals>();
        player.external_targets = &targets;
        targets.relations = &relations;
        targets.bindServices(sites, strength);
        return player;
    }

    std::string save(const auto& object) {
        std::ostringstream bytes;
        Serialization::OStream out{bytes, defs, {}};
        check(&(out << object) == &out, "wrong output stream");
        return bytes.str();
    }

    void load(const std::string& bytes, auto& object) {
        std::istringstream input(bytes);
        Serialization::IStream in{input, defs, {}};
        check(&(in >> object) == &in && input.peek() == EOF, "wrong input boundary");
    }
};

void archive(Fixture& f) {
    Definition::RepositoryTest::installTargets(*f.active.context.m_pkDefinitions, std::cin);
    Serialization::IStream in{std::cin, f.defs, {}};
    for (int i = 0; i < 43; ++i) {
        const int id = i < 41 ? i : i + 21;
        auto& player = f.bind(id, id == 63 ? init::barbarian : id == 62 ? init::free_cities :
                                  id >= 17 ? Simulation::Religion::minor_level : init::major);
        in >> *player.EditTargets();
        const auto& restored = player.GetTargets();
        check(restored.boundTo(player) && TargetsTest::registered(restored, id) &&
              TargetsTest::camps(restored) == (id == 63), "checkpoint owner and policy");
        check(restored.GetKnowledgeBase().game == &f.game && restored.GetKnowledgeBase().relations == &f.relations,
              "borrowed knowledge context");
        const auto bytes = f.save(restored);
        f.load(bytes, f.targets);
        check(f.save(restored) == bytes, "checkpoint reload changed Targets");
        std::cout.write(bytes.data(), bytes.size());
        f.targets.Uninitialize();
        player.external_targets = nullptr;
        check(player.GetSignals().turn_activate.Empty() && f.game.GetSignals().war_declared.Empty(),
              "stale checkpoint listener");
    }
    check(std::cin.peek() == EOF, "trailing archive data");
}

void playerBody(Fixture& f, Player::Instance& player, const std::string& expected) {
    using Part = init::PlayerPart;
    init::PlayerStream stream{f.config};
    Player::Instance::Formations formations{0};
    Player::Bonuses bonuses{player};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{formations, goodies, bonuses};
    records.target_definitions = &f.defs;
    std::ostringstream bytes;
    std::size_t start = 0;
    stream.WritePlayer(bytes, player, records, [&](Part part, auto& out, const auto&) {
        Write(out, part);
        if (part == Part::tactical) start = out.tellp();
        return part != Part::targets;
    });
    check(start && bytes.str().substr(start, expected.size()) == expected, "target boundary after Tactical");
    f.targets.Uninitialize();
    f.targets.bindServices(f.sites, f.strength);
    for (int i = 0; i < 2; ++i) {
        std::istringstream input(bytes.str());
        stream.ReadPlayer(input, player, records, [&](Part part, auto& in, auto&) {
            Part marker;
            Read(in, marker);
            return part != Part::targets && part == marker;
        });
        check(input.peek() == EOF && f.save(player.GetTargets()) == expected, "live player target reload");
    }
}

void roundtrip(Fixture& f) {
    constexpr auto camp = "TARGET_BARBARIAN_CAMP";
    const auto hash = Utilities::MakeHash(camp);
    std::ostringstream tables;
    for (int i = 0; i < 6; ++i) Write(tables, 0u);
    Write(tables, 1u);
    Write(tables, hash);
    std::istringstream metadata(tables.str());
    Definition::RepositoryTest::installTargets(*f.active.context.m_pkDefinitions, metadata);
    auto& player = f.bind(0, Simulation::Religion::minor_level);
    f.game.turn_state(0).alive = true;
    f.game.config.participants = {0};
    auto& sight = f.live.EditPlayerVisibility();
    sight.Initialize(f.map.GetGridWidth(), f.map.GetGridHeight(), true, false);
    sight.InitializePlayer(0);
    f.builder.definitions.resize(1);
    f.builder.definitions[0].camp = true;
    const auto index = f.map.GetPlotIndex({1, 2});
    f.yields.plots.at(index).improvement = 0;
    sight.EditVisibility(0).SetGroupVisibilityCount(Simulation::Visibility::combined, index, 1);

    AI::AiTarget row;
    row.TargetType = AI::AiTargetType{-7};
    row.Location = {8, 3};
    row.TargetId = Player::ComponentID(PlayerTypes{1}, 0x10005, Player::ComponentID::UNIT);
    row.TargetRange = 4;
    row.TargetPriority = -31;
    row.RefreshLocation = true;
    row.IsCurrentlyVisible = false;
    AI::AiTarget copy;
    f.load(f.save(row), copy);
    check(copy.TargetType == row.TargetType && copy.TargetId == row.TargetId && copy.Location == row.Location &&
          copy.TargetRange == 4 && copy.TargetPriority == -31 && copy.RefreshLocation && !copy.RefreshPriority &&
          !copy.IsCurrentlyVisible, "AiTarget scalar fields");
    AI::TargetList list;
    list.push_back(row);
    const auto listBytes = f.save(list);
    for (auto offset : {0u, 8u}) {
        auto bad = listBytes;
        bad[offset] = 2;
        reject([&] { f.load(bad, list); });
    }
    reject([&] { f.load(listBytes.substr(0, listBytes.size() - 1), list); });
    check(list.size() == 1 && list[0].TargetPriority == -31 && list[0].IsCurrentlyVisible,
          "failed extraction did not preserve partially read target");
    f.load(listBytes, list);
    check(list.size() == 1 && list[0].TargetId == row.TargetId, "TargetList replacement");
    std::ostringstream counters;
    for (int n : {1, 16, 4, 12}) Write(counters, n);
    AI::ExplorationInfo area(0);
    auto badCells = counters.str();
    badCells[0] = 2;
    reject([&] { f.load(badCells, area); });
    f.load(counters.str(), area);
    check(f.save(area) == counters.str(), "ExplorationInfo field order");

    AI::CivKnowledge knowledge;
    knowledge.Initialize(&player);
    auto& known = knowledge.m_knownCities.emplace_back();
    known.m_id = Player::CityID(PlayerTypes{1}, 0x20002);
    known.m_location = {9, 7};
    known.m_turnsSinceObservation = 5;
    std::ostringstream wire;
    Write(wire, 4);
    Write(wire, 0);
    Write(wire, 1u);
    Write(wire, hash);
    Write(wire, true);
    Write(wire, true);
    wire << f.save(knowledge);
    Write(wire, 1u);
    Write(wire, PlotCoord{2, 3});
    Write(wire, -6);
    Write(wire, 1u);
    Write(wire, 123u);
    wire << counters.str();
    for (unsigned word : {1, 456, 1, 10, 1, 2}) Write(wire, word);
    wire << f.save(list);
    const auto bytes = wire.str();
    auto& t = f.targets;
    player.external_targets = nullptr;
    reject([&] { f.load(bytes, t); });
    AI::Targets unbound;
    player.external_targets = &unbound;
    reject([&] { f.load(bytes, unbound); });
    player.external_targets = &t;
    for (auto offset : {0u, 4u, 18u, 22u}) {
        auto bad = bytes;
        bad[offset] = 99;
        reject([&] { f.load(bad, t); });
    }
    reject([&] { f.load(bytes.substr(0, bytes.size() - 1), t); });
    check(!t.IsInitialized() && player.GetSignals().turn_activate.Empty(), "premature signal installation");
    f.load(bytes, t);
    check(TargetsTest::registered(t, 0) && TargetsTest::cleanLoad(t), "target archive edits during load");
    check(f.save(t) == bytes && t.GetReleaseTurn() == -6 && TargetsTest::pending(t) &&
          std::ranges::equal(t.GetOperationStartPoints(), std::vector<PlotCoord>{{2, 3}}) && t.GetTargetList()[0].TargetPriority == -31,
          "restored Targets fields");
    check(t.GetAreaPercentRevealed(123) == 0.75f && t.GetRegionPercentRevealed(456) == 0.2f &&
          t.NumNotVisibleTiles() == 12 && t.NumUnrevealedTiles() == 4, "live exploration queries");
    auto missing = bytes;
    missing.replace(12, 4, 4, char(0xff));
    f.load(missing, t);
    t.CollectTargets();
    check(t.GetTargetList().size() == 0, "missing type inherited a previous desired flag");
    f.load(bytes, t);
    t.CollectTargets();
    check(t.GetTargetList().size() == 1 && t.GetTargetList()[0].TargetType == AI::AiTargetType{0} &&
          t.GetTargetList()[0].Location == PlotCoord{1, 2}, "restored mask did not drive live collection");
    f.load(bytes, t);
    playerBody(f, player, bytes);
    player.GetSignals().turn_activate.Emit(4, true);
    check(!TargetsTest::pending(t) && t.GetKnowledgeBase().GetKnownCity(0u).TimeSinceSeen() == 6 &&
          t.GetTargetList().size() == 1, "repeated load changed activation count");
    t.Uninitialize();
    // ReadPlayer installs a separate EventManager listener on war_declared.
    if (auto* events = player.EditEvents()) events->Uninitialize(true);
    check(player.GetSignals().turn_activate.Empty() && f.game.GetSignals().war_declared.Empty(), "stale subscriptions");
    player.external_targets = nullptr;
}
} // namespace

int main(int argc, char** argv) {
    Fixture f;
    const auto seed = f.gameplay.GetSeed();
    if (argc == 2 && std::string_view(argv[1]) == "--archive") archive(f);
    else roundtrip(f);
    check(f.gameplay.GetSeed() == seed && !f.gameplay.GetCallCount(), "target stream consumed gameplay RNG");
}
