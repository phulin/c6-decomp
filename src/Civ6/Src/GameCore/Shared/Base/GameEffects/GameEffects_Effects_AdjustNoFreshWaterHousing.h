#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustNoFreshWaterHousing final : public GameEffects::Effects::CityEffect {
    bool m_NoHousing;
public:
    // XP2 declaration 0x234dd30
    static const char * GetTypeName();
    // XP2 declaration 0x234dd40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234dd50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234ddb0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x234dde0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
