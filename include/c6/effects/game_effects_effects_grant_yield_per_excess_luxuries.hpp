#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerExcessLuxuries
namespace GameEffects::Effects {
class GrantYieldPerExcessLuxuries : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2434a70
    virtual ~GrantYieldPerExcessLuxuries();  // virtual slot 0
    // XP2 declaration 0x24f3060
    GrantYieldPerExcessLuxuries();
    // XP2 declaration 0x236ef10
    static const char * GetTypeName();
    // XP2 declaration 0x236ef20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ef30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236eff0
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x236f060
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
    // XP2 declaration 0x236f070
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::YieldTypes m_Yield;  // offset 0x8
    int m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
