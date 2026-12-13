#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerFeatureTypeInCity
namespace GameEffects::Effects {
class GrantYieldPerFeatureTypeInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2434a90
    virtual ~GrantYieldPerFeatureTypeInCity();  // virtual slot 0
    // XP2 declaration 0x24f35c0
    GrantYieldPerFeatureTypeInCity();
    // XP2 declaration 0x236f080
    static const char * GetTypeName();
    // XP2 declaration 0x236f090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236f0a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236f190
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x236f2c0
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
    // XP2 declaration 0x236f2d0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::FeatureTypes m_Feature;  // offset 0x8
    GameCore::YieldTypes m_Yield;  // offset 0xc
    int m_Amount;  // offset 0x10
};
}
#endif // XP2 scaffold
