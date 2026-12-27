#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustDistrictBuildingProduction final : public GameEffects::Effects::CityEffect {
    GameCore::DistrictTypes m_DistrictType;
    int m_Amount;
public:
    // XP2 declaration 0x23cff10
    static const char * GetTypeName();
    // XP2 declaration 0x23cff20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cff30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cfff0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23d0020
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
