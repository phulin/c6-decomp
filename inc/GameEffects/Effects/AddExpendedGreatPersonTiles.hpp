#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/GreatWorkSlotTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AddExpendedGreatPersonTiles final : public GameEffects::Effects::CityEffect {
    GameCore::BuildingTypes m_eBuilding;
    GameCore::GreatWorkSlotTypes m_eSlotType;
    int m_iAmount;
public:
    // XP2 declaration 0x2343d70
    static const char * GetTypeName();
    // XP2 declaration 0x2343d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2343d90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2343e10
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2343e30
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
