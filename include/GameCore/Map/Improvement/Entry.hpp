#pragma once

#include "GameCore/Map/Improvement/Builder.hpp"
#include "Simulation/Initialization/Types.hpp"

namespace Simulation::Movement { struct Relations; }
namespace Simulation { struct ClanEntry; }
namespace Simulation { struct TurnUnit; }
namespace Simulation::Combat { class HealthEffects; }
namespace GameCore::Player {

struct Goody_Hut;

struct Stats;

} // namespace GameCore::Player

namespace Simulation::ImprovementEntry {

using Initialization::Id;
using Initialization::Hash;

using Plot = GameCore::Map::IInstance::Plot;

// The first pass charges health and signals per living owner. The second pass
// adjusts visibility counters and the property used by end-of-turn healing.
struct Damage {
    Id total = 0;
    std::array<Id, 64> by_owner{};
};

struct Rules {
    GameCore::Map::Improvement::Builder& build;
    const Simulation::Movement::Relations& relations;
    Combat::HealthEffects& health;
    std::array<GameCore::Player::Stats*, 64> stats{};
    bool clans_active = false;
    ClanEntry* clans = nullptr;
    std::array<GameCore::Player::Goody_Hut*, 64> villages{};
    std::function<void(const Plot&, Hash)> visibility_report{};
    std::function<void(const TurnUnit&, Id owner, Id damage)> damage_signal{};
    std::function<void(GameCore::Unit::Instance&, const Plot&)> enter_camp{};
    std::function<void(GameCore::Unit::Instance*, const Plot&, Id improvement)> village{};
    std::function<void(GameCore::Unit::Instance*, const Plot&, Id improvement)> activated{};
    std::function<void(GameCore::Unit::Instance*, const Plot&, Id improvement, Id owner, Id gold)> removed{};
    std::function<void(Id improvement, GameCore::Unit::Instance&)> cleared{};

    void HandleImprovementVisUpdates(const Plot*, Id change);
    void ApplyDamageAt(Damage&, const Plot* other, const Plot& center, Id player, Id change);
    Id UnitTakeMovementDamage(TurnUnit*, PlotCoord previous);
    bool UnitActivateImprovement(GameCore::Unit::Instance*, const Plot*);
    void UnitMoved(GameCore::Unit::Instance&, PlotCoord previous);
    void placed(Id owner, Simulation::Movement::Id unit, PlotCoord previous);
};

} // namespace Simulation::ImprovementEntry
