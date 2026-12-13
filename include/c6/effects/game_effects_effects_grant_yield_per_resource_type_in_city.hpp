#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerResourceTypeInCity
namespace GameEffects::Effects {
class GrantYieldPerResourceTypeInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2434ad0
    virtual ~GrantYieldPerResourceTypeInCity();  // virtual slot 0
    // XP2 declaration 0x24f4080
    GrantYieldPerResourceTypeInCity();
    // XP2 declaration 0x236f4c0
    static const char * GetTypeName();
    // XP2 declaration 0x236f4d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236f4e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236f600
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x236f670
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
    // XP2 declaration 0x236f680
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::ResourceTypes m_Resource;  // offset 0x8
    GameCore::YieldTypes m_Yield;  // offset 0xc
    int m_Amount;  // offset 0x10
    bool m_Improved;  // offset 0x14
};
}
#endif // XP2 scaffold
