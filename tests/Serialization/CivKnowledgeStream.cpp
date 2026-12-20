#include "GameCore/AI/ValueManager.hpp"
#include "DefinitionContext.hpp"
#include "KnowledgeCatalogs.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/CivKnowledgeStream.hpp"

#include <iostream>
#include <sstream>

namespace {
using namespace GameCore;
using Simulation::MessageStream::Write;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct ContextFixture : Simulation::Test::DefinitionContext {
    ContextFixture() {
        context.m_pkDefinitions = std::make_unique<Definition::Repository>();
        gameplay.Initialize(12345);
    }
};

struct Fixture : ContextFixture {
    AI::ValueManager rules{};
    AI::Targets targets;
    Player::Instance player;

    Fixture() {
        player.external_targets = &targets;
        targets.EditKnowledgeBase().game = &game;
    }

    void install(std::istream& in) {
        Definition::RepositoryTest::installKnowledge(*context.m_pkDefinitions, in);
    }

    void load(const std::string& bytes, auto& record) {
        std::istringstream input(bytes);
        Serialization::IStream in{input, rules, {}};
        in >> record;
        check(input.peek() == EOF, "trailing record bytes");
    }

    std::string save(const auto& record) {
        std::ostringstream output;
        Serialization::OStream out{output, rules, {}};
        out << record;
        return output.str();
    }
};

void archive(Fixture& f) {
    f.install(std::cin);
    Serialization::IStream in{std::cin, f.rules, {}};
    auto& knowledge = f.player.EditTargets()->EditKnowledgeBase();
    unsigned cities = 0, districts = 0, works = 0;
    for (unsigned i = 0; i < 43; ++i) {
        in >> knowledge;
        const auto& observed = f.player.GetTargets().GetKnowledgeBase();
        cities += observed.NumKnownCities();
        for (const auto& city : observed.GetKnownCities()) {
            districts += city.m_cityDefenses.size();
            works += city.GetCityGreatWorks().size();
        }
        const auto bytes = f.save(observed);
        if (observed.NumKnownCities()) {
            const auto id = observed.GetKnownCity(0u).GetId();
            knowledge.DestroyCity(id);
            check(!observed.GetKnownCity(id), "city observation survived removal");
        }
        f.load(bytes, knowledge);
        check(f.save(observed) == bytes, "checkpoint reload changed knowledge");
        std::cout.write(bytes.data(), bytes.size());
    }
    check(std::cin.peek() == EOF && cities == 4254 && districts == 6513 && works == 2080,
          "checkpoint observation counts");
}

void roundtrip(Fixture& f) {
    std::ostringstream tables;
    for (unsigned hash : {101, 102, 103, 104, 105, 106}) {
        Write(tables, 1u);
        Write(tables, hash);
    }
    std::istringstream input(tables.str());
    f.install(input);
    AI::CivKnowledge source;
    check(source.m_owner == PlayerTypes{-1} && !source.NumKnownCities() && !source.NumKnownCamps() &&
          source.m_playerKnowledge.empty() && source.m_warKnowledge.empty() &&
          source.m_totalHostileArmiesOfType.get().empty() &&
          source.m_yieldAverage.empty() && source.m_yieldError.empty(), "empty until initialized despite catalog rows");
    for (const auto& army : source.m_playerArmies) check(!army.size(), "army allocated before initialization");
    source.m_owner = PlayerTypes{3};
    source.m_tradeKnowledge.Initialize(source.m_owner);
    source.m_playerKnowledge.resize(64);
    source.m_warKnowledge.resize(64);
    source.m_yieldAverage.push_back(FixedPointT<8>::FromRaw(777));
    source.m_yieldError.push_back(FixedPointT<8>::FromRaw(-321));
    source.m_totalHostileArmiesOfType.Reset(17);
    auto& city = source.m_knownCities.emplace_back();
    city.m_id = Player::CityID(PlayerTypes{4}, 0x12345);
    city.m_cityReligion = ReligionTypes{0};
    city.m_expectedYield = {27};
    city.m_hasBuildings.assign(1, false);
    city.m_buildingsInProgress.assign(1, true);
    city.m_cityDistricts = {2};
    city.m_greatWorksInCity = {GreatWorkListIndex{34}};
    city.m_ownedResources.Reset(3);
    auto& defense = city.m_cityDefenses.emplace_back();
    defense.District = DistrictTypes{0};
    defense.GarrisonDefense = 44;
    defense.OuterDefense = 29;
    defense.AttackStrength = 38;
    AI::DistrictDefenses restored;
    f.load(f.save(defense), restored);
    check(restored.AttackStrength == 38 && restored.District == DistrictTypes{0}, "district defense");
    AI::CityKnowledge copy;
    f.load(f.save(city), copy);
    check(copy.GetDefense(false) == 34 && copy.GetDefense(true) == 44 && copy.GetOwnedResources()[0] == 3,
          "city defense and resources");
    const auto bytes = f.save(source);
    auto& knowledge = f.player.EditTargets()->EditKnowledgeBase();
    for (int pass = 0; pass < 2; ++pass) {
        f.load(bytes, knowledge);
        const auto& observed = f.player.GetTargets().GetKnowledgeBase();
        check(observed.game == &f.game && f.save(observed) == bytes, "borrowed host and complete record");
        check(!observed.GetKnownCity(Player::CityID(PlayerTypes{3}, 0x12345)), "same ID under another owner");
        check(observed.GetKnownCity(city.GetId()) && observed.IsAnyoneBuilding(BuildingTypes{0}, true) &&
              observed.GetAverageYield(YieldTypes{0}).raw == 777 && observed.GetYieldError(YieldTypes{0}).raw == -321 &&
              observed.GetTotalHostileArmiesOfType(UnitTypes{0}) == 17, "restored NPC observation");
        knowledge.DestroyCity(city.GetId());
        check(!observed.IsAnyoneBuilding(BuildingTypes{0}, true), "destroyed observation still visible");
    }
    auto reject = [&](const std::string& bad) {
        try { f.load(bad, knowledge); }
        catch (const std::invalid_argument&) { return; }
        catch (const std::runtime_error&) { return; }
        throw std::runtime_error("accepted malformed knowledge");
    };
    for (unsigned offset : {0u, 12u, 67u}) {
        auto bad = bytes;
        bad[offset] = 1;
        reject(bad);
    }
    for (auto cut : {std::size_t(8), std::size_t(68), bytes.size() - 1}) reject(bytes.substr(0, cut));
    f.load(bytes, knowledge);
    check(f.save(knowledge) == bytes, "reuse after failed load");
}
} // namespace

int main(int argc, char** argv) {
    Fixture f;
    const auto seed = f.gameplay.GetSeed();
    if (argc == 2 && std::string_view(argv[1]) == "--archive") archive(f);
    else roundtrip(f);
    check(f.gameplay.GetSeed() == seed && !f.gameplay.GetCallCount(), "knowledge stream consumed gameplay RNG");
}
