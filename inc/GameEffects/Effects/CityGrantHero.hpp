#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/HeroClassTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class CityGrantHero final : public GameEffects::Effects::CityEffect {
    GameCore::HeroClassTypes m_HeroClassType;
    GameCore::BuildingTypes m_LocationBuildingType;
public:
    // XP2 declaration 0x235ebd0
    static const char * GetTypeName();
    // XP2 declaration 0x235ebe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235ec80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235ed30
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235ed80
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x235ed90
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
