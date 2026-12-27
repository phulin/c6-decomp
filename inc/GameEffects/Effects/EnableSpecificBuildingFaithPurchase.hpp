#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BuildingTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class EnableSpecificBuildingFaithPurchase final : public GameEffects::Effects::CityEffect {
    GameCore::BuildingTypes m_eBuilding;
public:
    // XP2 declaration 0x23695d0
    static const char * GetTypeName();
    // XP2 declaration 0x23695e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23695f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2369670
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2369690
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
