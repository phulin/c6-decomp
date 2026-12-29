#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_DistrictEffect.h"

namespace GameEffects::Effects {

class AdjustDistrictYieldModifier final : public GameEffects::Effects::DistrictEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x234b0e0
    static const char * GetTypeName();
    // XP2 declaration 0x234b0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234b100
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234b1c0
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x234b1e0
    virtual bool Remove(GameEffects::DistrictReference object);
};

} // namespace GameEffects::Effects
