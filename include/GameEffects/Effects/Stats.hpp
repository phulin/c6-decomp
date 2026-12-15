#pragma once

#include "GameCore/Player/Stats.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437fe0
struct AdjustPlayerScienceVPPerTurn {
    Simulation::Stats::Int amount_q8 = 0;
    bool Initialize(Simulation::Stats::Int value_q8 = 0);
    bool Apply(GameCore::Player::Stats&) const;
    bool Remove(GameCore::Player::Stats&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2604150
    static void Construct();
};

} // namespace GameEffects::Effects
