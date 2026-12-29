#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_DistrictEffect.h"

namespace GameEffects::Effects {

class AdjustDistrictBaseYieldChange final : public GameEffects::Effects::DistrictEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x234a2a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234a2c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234a380
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x234a3a0
    virtual bool Remove(GameEffects::DistrictReference object);
};

} // namespace GameEffects::Effects
