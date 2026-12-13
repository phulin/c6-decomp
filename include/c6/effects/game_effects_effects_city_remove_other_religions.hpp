#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::CityRemoveOtherReligions
namespace GameEffects::Effects {
class CityRemoveOtherReligions : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2433c00
    virtual ~CityRemoveOtherReligions();  // virtual slot 0
    // XP2 declaration 0x24d33a0
    CityRemoveOtherReligions();
    // XP2 declaration 0x235f2a0
    static const char * GetTypeName();
    // XP2 declaration 0x235f2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235f2c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x235f340
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x235f3b0
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
