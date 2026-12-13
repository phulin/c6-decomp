#pragma once

#include "c6/builder.hpp"

namespace c6 { struct ClanEntry; }
namespace c6::village { struct GoodyHut; }
namespace c6::stats { struct Stats; }

namespace c6::improvement_entry {

using initialization::Id;
using initialization::Hash;
using initialization::StartingUnit;
using Plot = Map::Plot;

// The first pass charges health and signals per living owner. The second pass
// adjusts visibility counters and the property used by end-of-turn healing.
struct Damage {
    Id total = 0;
    std::array<Id, 64> by_owner{};
};

struct Rules {
    builder::World& build;
    const movement::Relations& relations;
    combat::HealthEffects& health;
    std::array<stats::Stats*, 64> stats{};
    bool clans_active = false;
    ClanEntry* clans = nullptr;
    std::array<village::GoodyHut*, 64> villages{};
    std::function<void(const Plot&, Hash)> visibility_report{};
    std::function<void(const TurnUnit&, Id owner, Id damage)> damage_signal{};
    std::function<void(StartingUnit&, const Plot&)> enter_camp{};
    std::function<void(StartingUnit*, const Plot&, Id improvement)> village{};
    std::function<void(StartingUnit*, const Plot&, Id improvement)> activated{};
    std::function<void(StartingUnit*, const Plot&, Id improvement, Id owner, Id gold)> removed{};
    std::function<void(Id improvement, StartingUnit&)> cleared{};

    void HandleImprovementVisUpdates(const Plot*, Id change);
    void ApplyDamageAt(Damage&, const Plot* other, const Plot& center, Id player, Id change);
    Id UnitTakeMovementDamage(TurnUnit*, PlotCoord previous);
    bool UnitActivateImprovement(StartingUnit*, const Plot*);
    void UnitMoved(StartingUnit&, PlotCoord previous);
    void placed(Id owner, movement::Id unit, PlotCoord previous);
};

} // namespace c6::improvement_entry

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2bea8b0
// DWARF Rules_Improvement.cpp:60; GameCore::Rules::Improvements::Get()
GameCore::Rules::Improvements::Instance & GameCore::Rules::Improvements::Get();
#endif // XP2 scaffold: outside stock declarations
