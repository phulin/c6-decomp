#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityProperty
namespace GameEffects::Effects {
class AdjustCityProperty : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2431420
    virtual ~AdjustCityProperty();  // virtual slot 0
    // XP2 declaration 0x2477300
    AdjustCityProperty();
    // XP2 declaration 0x23476b0
    static const char * GetTypeName();
    // XP2 declaration 0x23476c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23476d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23477c0
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x2347830
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    int32_t m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
