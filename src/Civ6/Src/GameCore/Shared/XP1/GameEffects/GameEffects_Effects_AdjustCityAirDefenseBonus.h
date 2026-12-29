#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityAirDefenseBonus final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a24c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a24d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a24e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a2560
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a2580
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
