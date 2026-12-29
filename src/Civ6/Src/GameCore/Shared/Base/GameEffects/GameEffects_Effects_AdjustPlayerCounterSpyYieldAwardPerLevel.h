#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerCounterSpyYieldAwardPerLevel final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    int m_PerXLevel;
public:
    // XP2 declaration 0x234e360
    static const char * GetTypeName();
    // XP2 declaration 0x234e370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234e380
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234e480
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234e4b0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
