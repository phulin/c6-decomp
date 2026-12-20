#pragma once

#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"

#include <stdexcept>

namespace unit_combat_tests {
using namespace Simulation;
using namespace Simulation::Combat;
using Int = std::int32_t;

struct Fixture : SkipTurn::Effects {
    GameCore::Random random;
    GameCore::Unit::Instance unit{0, 0, 7};
    MeleeUnit& health = unit.health;
    Simulation::Movement::Unit move;
    SkipTurn::Context context{};
    GameCore::Unit::Operations::Manager manager{move, unit.operations, nullptr, context, *this};
    TurnUnit turn{move, health, unit.operations};
    UnitMaintenance maintenance{turn};
    PlayerPromotions promotions{random, 5, {}, {}};
    bool promote = false, notice = false;
    GameCore::Unit::Experience xp{unit, health, promotions, promote, notice};
    RangedOperations::Actor actor{manager, maintenance, {xp}};
    CoastalRaid::Modifiers& raid = health.raid;
    UnitPillage::Modifiers pillage;
    GameCore::Unit::CombatModifiers modifiers{actor};

    std::optional<bool> CanStartOperation(Int, Int, Int) override { throw std::logic_error("operation"); }
    void Send(Int, Simulation::Movement::Id, SkipTurn::Event) override { throw std::logic_error("send"); }
    void ProcessPending() override { throw std::logic_error("pending"); }
    void UpdateEndTurnBlockingState(Int) override { throw std::logic_error("blocking"); }
};
} // namespace unit_combat_tests
