#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::CityGrantHero
namespace GameEffects::Effects {
class CityGrantHero : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2433ba0
    virtual ~CityGrantHero();  // virtual slot 0
    // XP2 declaration 0x24d1fb0
    CityGrantHero();
    // XP2 declaration 0x235ebd0
    static const char * GetTypeName();
    // XP2 declaration 0x235ebe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235ec80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x235ed30
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x235ed80
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
    // XP2 declaration 0x235ed90
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::HeroClassTypes m_HeroClassType;  // offset 0x8
    GameCore::BuildingTypes m_LocationBuildingType;  // offset 0xc
};
}
#endif // XP2 scaffold
