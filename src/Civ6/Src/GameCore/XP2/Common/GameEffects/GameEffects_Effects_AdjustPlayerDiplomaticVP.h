#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_TooltippedTrackedValue.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerDiplomaticVP final : public GameEffects::Effects::PlayerEffect, private GameEffects::Effects::TooltippedTrackedValue {
    bool m_bVictoryResolution;
public:
    // XP2 declaration 0x23d32d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d32e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3390
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d32f0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3380
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
