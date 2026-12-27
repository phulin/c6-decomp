#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BuildingTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityEntertainmentFromWonderAdjacentNextToLake final : public GameEffects::Effects::CityEffect {
    GameCore::BuildingTypes m_eBuildingType;
public:
    // XP2 declaration 0x2346700
    static const char * GetTypeName();
    // XP2 declaration 0x2346710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2346720
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23467b0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2346880
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x2346890
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
