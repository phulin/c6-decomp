#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "SpyEffectFixture.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include <stdexcept>

namespace {
using namespace Simulation;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void assignment_modifiers() {
    Test::CityProductionFixture f;
    auto& record = f.roster.grants.units.try_emplace(65536, 0, 0, 65536).first->second;
    PlayerPromotions pool{f.gameplay, 5, {}, {}};
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{record, record.health, pool, ready, notify};
    SpyUnit spy{xp};
    UnitOperations::Definitions definitions{{{SkipTurn::skip_hash}}};
    SpyOperations::Types types{definitions, {0}};
    UnitOperations::Registry operations{definitions};
    TrainingDistricts training{f.map, {}};
    TeleportOperations::World placement{f.world, training};
    GameCore::Diplomacy::Manager sessions;
    GameCore::Game::DiplomaticRelations relations{2};
    Contact::Manager contacts{f.game, relations, sessions, 0};
    GameCore::Rules::Espionage::Shared::Instance missions{placement, contacts, types, operations, 10, 3};
    auto& unit = missions.units[0].try_emplace(record.id, spy, types).first->second;
    Test::UnitAmountFixture live{f.cities, record};
    live.effects.units()->spies = &missions;
    unit.ChangeEstablishInCityTimeReduction(-5);
    unit.ChangeCounterSpyAdjacentLevelBoost(1);
    unit.SetCounterSpyEntireCity(true);
    check(unit.GetEstablishInCityTimeReduction() == -5 && unit.GetCounterSpyAdjacentLevelBoost() == 1 &&
          unit.IsCounterspyEntireCity(), "independent espionage fields");
    using Time = GameEffects::Effects::AdjustSpyEstablishTime;
    using Levels = GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost;
    using Area = GameEffects::Effects::AdjustSpyCounterspyEntireCity;
    auto timing = Test::SpyEffect<Time>(live);
    auto levels = Test::SpyEffect<Levels>(live);
    auto area = Test::SpyEffect<Area>(live);
    check(timing->Apply(live.subject, 1) && levels->Apply(live.subject, 1) && area->Apply(live.subject, 1) &&
          unit.GetEstablishInCityTimeReduction() == -5 && unit.GetCounterSpyAdjacentLevelBoost() == 1 &&
          unit.IsCounterspyEntireCity(), "default modifier arguments");
    timing = Test::SpyEffect<Time>(live, {{"ReductionPercent", "30.99609375"}});
    levels = Test::SpyEffect<Levels>(live, {{"Amount", "-1.00390625"}});
    area = Test::SpyEffect<Area>(live, {{"EntireCity", "false"}});
    check(timing->Apply(live.subject, 1) && unit.GetEstablishInCityTimeReduction() == 25 &&
          timing->Remove(live.subject, 1) && unit.GetEstablishInCityTimeReduction() == -5, "establishment modifier Q8");
    check(levels->Apply(live.subject, 1) && unit.GetCounterSpyAdjacentLevelBoost() == -1 &&
          levels->Remove(live.subject, 1) && unit.GetCounterSpyAdjacentLevelBoost() == 1, "negative level Q8");
    check(area->Apply(live.subject, 1) && !unit.IsCounterspyEntireCity() &&
          area->Remove(live.subject, 1) && unit.IsCounterspyEntireCity(), "remove writes inverse");
    Modifiers::ModifierRegistry registry;
    auto hash = GameCore::Utilities::MakeHash(Time::GetTypeName());
    registry.rows.push_back({0, hash, 17});
    Modifiers::RegisterEffects(registry, live.effects);
    live.definition->arguments = {{"ReductionPercent", "6"}};
    auto product = registry.effects.at(0)->create(live.definition, live.owner);
    check(product && product->apply(live.subject, 17) && unit.GetEstablishInCityTimeReduction() == 1 &&
          product->remove(live.subject, 17) && unit.GetEstablishInCityTimeReduction() == -5,
          "registered unit product dispatches through the mission manager");
    unit.ChangeEstablishInCityTimeReduction(INT32_MIN);
    unit.ChangeCounterSpyAdjacentLevelBoost(INT32_MAX);
    check(unit.GetEstablishInCityTimeReduction() == INT32_MAX - 4 &&
          unit.GetCounterSpyAdjacentLevelBoost() == INT32_MIN, "modifier addition wraps");
}

} // namespace

int main() {
    assignment_modifiers();
}
