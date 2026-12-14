#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class CityGrantHero : public GameEffects::Effects::CityEffect {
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
    // XP2 declaration 0x2433ba0
    virtual ~CityGrantHero();
    // XP2 declaration 0x24d1fb0
    CityGrantHero();
private:
    GameCore::HeroClassTypes m_HeroClassType;  // 0x8
    GameCore::BuildingTypes m_LocationBuildingType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
