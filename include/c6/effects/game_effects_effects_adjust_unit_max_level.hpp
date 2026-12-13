#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMaxLevel
namespace GameEffects::Effects {
class AdjustUnitMaxLevel : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x24332d0
    virtual ~AdjustUnitMaxLevel();  // virtual slot 0
    // XP2 declaration 0x24c0e20
    AdjustUnitMaxLevel();
    // XP2 declaration 0x2359600
    static const char * GetTypeName();
    // XP2 declaration 0x2359610
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359620
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23596a0
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x23596c0
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
