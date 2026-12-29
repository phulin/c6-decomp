#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_DistrictEffect.h"

namespace GameEffects::Effects {

class AdjustDistrictYieldChange final : public GameEffects::Effects::DistrictEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x234afc0
    static const char * GetTypeName();
    // XP2 declaration 0x234afd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234afe0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234b0a0
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x234b0c0
    virtual bool Remove(GameEffects::DistrictReference object);
};

} // namespace GameEffects::Effects
