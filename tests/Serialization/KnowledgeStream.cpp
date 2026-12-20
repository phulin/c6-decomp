#include "GameCore/AI/ValueManager.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/KnowledgeStream.hpp"
#include "Serialization/Stream.hpp"

#include <iostream>
#include <sstream>

namespace GameCore::Definition {
struct RepositoryTest {
    static void install(Repository& repo, const std::vector<unsigned>& hashes) {
        auto& units = repo.m_UnitDefinitions;
        units.clear();
        for (auto hash : hashes) {
            auto row = std::make_unique<Unit>();
            row->SetCollectionIndex(units.GetCount());
            row->m_UnitTypeHash = hash;
            units.push_back(std::move(row));
        }
    }
};
} // namespace GameCore::Definition

namespace {
namespace ai = GameCore::AI;
using GameCore::PlayerTypes;
using GameCore::Definition::RepositoryTest;
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Simulation::Test::DefinitionContext {
    ai::ValueManager rules{};
    Fixture() {
        context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        gameplay.Initialize(12345);
    }
};

void archive(Fixture& f) {
    std::vector<unsigned> hashes(116);
    for (auto& hash : hashes) Read(std::cin, hash);
    RepositoryTest::install(*f.context.m_pkDefinitions, hashes);
    Serialization::IStream in{std::cin, f.rules, {}};
    Serialization::OStream out{std::cout, f.rules, {}};
    ai::CivKnowledge knowledge;
    const auto& units = GameCore::Definitions::GetUnitDefinitions();
    knowledge.m_totalHostileArmiesOfType.Initialize(0);
    auto& hostile = knowledge.m_totalHostileArmiesOfType.edit();
    unsigned camps = 0, observations = 0;
    for (unsigned owner = 0; owner < 43; ++owner) {
        auto list = [&](auto& rows, unsigned maximum) {
            unsigned count;
            Read(in.bytes, count);
            check(count <= maximum, "unexpected knowledge list size");
            rows.clear();
            rows.reserve(count);
            for (unsigned i = 0; i < count; ++i) in >> rows.emplace_back();
            Write(out.bytes, unsigned(rows.size()));
            for (const auto& row : rows) out << row;
        };
        list(knowledge.m_barbarians, 3);
        camps += knowledge.NumKnownCamps();
        list(knowledge.m_playerKnowledge, 64);
        Serialization::ReadIndexHashArray(in.bytes, hostile.data(), units);
        Serialization::WriteIndexHashArray(out.bytes, hostile.data(), units);
        list(knowledge.m_warKnowledge, 64);
        unsigned armies;
        Read(in.bytes, armies);
        check(armies == 64, "army array size");
        Write(out.bytes, armies);
        for (auto& army : knowledge.m_playerArmies) {
            in >> army;
            for (const auto& rows : army) observations += rows.size();
            out << army;
        }
        in >> knowledge.m_tradeKnowledge;
        out << knowledge.GetTradeKnowledge();
    }
    check(std::cin.peek() == EOF && camps == 50 && observations == 10419, "archived knowledge population");
}

std::string words(std::initializer_list<int> fields) {
    std::ostringstream result;
    for (int field : fields) Write(result, field);
    return result.str();
}

void roundtrip(Fixture& f) {
    RepositoryTest::install(*f.context.m_pkDefinitions, {101, 202});
    ai::Targets targets;
    auto& k = targets.EditKnowledgeBase();
    k.game = &f.game;
    f.game.player_to_index[1] = 0;
    GameCore::Player::Instance owner;
    owner.external_targets = &targets;
    k.m_barbarians.emplace_back();
    k.m_playerKnowledge.resize(1);
    k.m_warKnowledge.resize(2);
    auto& army = k.m_playerArmies[1];
    auto& camp = k.m_barbarians[0];
    auto& player = k.m_playerKnowledge[0];
    auto& war = k.EditWarKnowledge(PlayerTypes{1});
    auto& trade = k.m_tradeKnowledge;
    auto load = [&](const std::string& bytes, auto&... values) {
        std::istringstream input(bytes);
        Serialization::IStream in{input, f.rules, {}};
        (in >> ... >> values);
        check(input.peek() == EOF, "trailing knowledge bytes");
    };
    auto save = [&](const auto&... values) {
        std::ostringstream output;
        Serialization::OStream out{output, f.rules, {}};
        (out << ... << values);
        return output.str();
    };
    const auto absent = words({4}) + char(0);
    const auto present = words({4}) + char(1);
    const auto sighting = words({2, -2, 13, 2, 3, 4, 17, 19, 21});
    const auto force = present + words({2, 101, 0, 202, 1}) + sighting;
    const auto site = words({1, 8, 9, 6, 202});
    const auto progress = words({1, 1, 97});
    const auto conflict = words({1, 1, 234, -4000}) + char(1);
    const auto route = words({1, 63, 0x2003f, 37, 0x20001, 42, 2, 301, -11, 1, 210, 0, 1, 500});
    const auto bytes = force + site + progress + conflict + route;
    check(save(army) == absent, "uninitialized army");
    for (int repeat = 0; repeat < 2; ++repeat) {
        load(bytes, army, camp, player, war, trade);
        check(save(army, camp, player, war, trade) == bytes, "knowledge field order");
        const auto& enemy = k.GetArmyKnowledge(PlayerTypes{1});
        ai::ArmyKnowledge::UnitInfoList seen;
        check(enemy.UnitsIn(1, 17, 99, seen) == 1 && seen[0].KnownDamage == 13 &&
              int(seen[0].MilitaryFormation) == 2 && seen[0].Location == GameCore::PlotCoord{3, 4} &&
              seen[0].RegionId == 19 && enemy.GetUnit(1, 0) == UINT32_MAX - 1, "restored army query");
        check(k.GetKnownBarbCamps()[0].GetLocation() == GameCore::PlotCoord{8, 9}, "camp location");
        check(k.GetPlayerKnowledge(PlayerTypes{1}).VictoryProgress().raw == 97, "victory progress");
        check(war.Opponent() == PlayerTypes{1} && war.Goal().raw == 234, "war opponent and goal");
        check(ai::ValueManager::GetBestTradeRouteValue(&owner).raw == 500, "restored route valuation");

        load(absent, army);
        check(save(army) == force, "absent army preserves prior knowledge");
        army.IncrementTurn();
        camp.IncrementTurn();
        player.Update(f.game);
        war.DecayScore();
        trade.Reset();
        check(!enemy[1] && save(camp) == words({1, 8, 9, 7, 202}) && !player.VictoryProgress().raw &&
              k.GetWarKnowledge(PlayerTypes{1}).CurrentWarScore().raw == -1440 &&
              !ai::ValueManager::GetBestTradeRouteValue(&owner).raw, "knowledge turn after load");
    }

    RepositoryTest::install(*f.context.m_pkDefinitions, {202, 101});
    load(force + site, army, camp);
    check(army[0] == 1 && !army[1] && save(camp) == site, "unit definition remapping");
    load(present + words({3, 999, 1}) + sighting + words({202, 1}) + sighting + words({202, 0}), army);
    check(!army[0] && !army[1], "discard unknown bucket and replace repeated bucket");
    load(words({1, 8, 9, 6, 999}), camp);
    check(save(camp) == words({1, 8, 9, 6, -1}), "unknown guard");

    auto reject = [&](const std::string& bad) {
        std::istringstream input(bad);
        Serialization::IStream in{input, f.rules, {}};
        try { in >> army >> camp >> player >> war >> trade; }
        catch (const std::runtime_error&) { return; }
        catch (const std::invalid_argument&) { return; }
        throw std::runtime_error("accepted malformed knowledge");
    };
    for (std::size_t i = 0; i < bytes.size(); ++i) reject(bytes.substr(0, i));
    for (unsigned offset : {0u, 21u, 25u, 61u, 81u, 93u, 110u, 134u, 146u}) {
        auto bad = bytes;
        reject(bad.replace(offset, 4, 4, char(0xff)));
    }
    load(bytes, army, camp, player, war, trade);
    check(army[0] == 1 && save(trade) == route, "reuse after interrupted load");
}
} // namespace

int main(int argc, char** argv) {
    Fixture f;
    const auto seed = f.gameplay.GetSeed();
    if (argc == 2 && std::string_view(argv[1]) == "--archive") archive(f);
    else roundtrip(f);
    check(f.gameplay.GetSeed() == seed && !f.gameplay.GetCallCount(), "knowledge changed gameplay RNG");
}
