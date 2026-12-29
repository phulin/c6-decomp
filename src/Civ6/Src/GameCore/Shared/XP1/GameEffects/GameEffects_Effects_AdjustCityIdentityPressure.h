#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityIdentityPressure final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a3250
    static const char * GetTypeName();
    // XP2 declaration 0x23a3260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a3270
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a32f0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a3330
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
