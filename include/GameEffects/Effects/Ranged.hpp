#pragma once

#include "GameCore/Combat/Ranged.hpp"

#include <optional>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432c60
struct AdjustUnitBypassCombatUnit {
    Simulation::RangedOperations::Id enabled = 0;
    bool Initialize(std::optional<bool> bypass);
    bool Apply(Simulation::RangedOperations::Unit&) const;
    bool Remove(Simulation::RangedOperations::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b2160
    static void Construct();
};

// Linux XP2 RVA 0x2438590
struct AdjustUnitFightWhileEmbarked {
    Simulation::RangedOperations::Id enabled = 0;
    bool Initialize(std::optional<bool> can_fight);
    bool Apply(Simulation::RangedOperations::Unit&) const;
    bool Remove(Simulation::RangedOperations::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2612de0
    static void Construct();
};

} // namespace GameEffects::Effects
