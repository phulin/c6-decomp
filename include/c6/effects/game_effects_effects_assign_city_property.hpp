#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AssignCityProperty
namespace GameEffects::Effects {
class AssignCityProperty : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2433960
    // XP2 declaration 0x2433990
    virtual ~AssignCityProperty();  // virtual slot 0
    // XP2 declaration 0x24cf150
    AssignCityProperty();
    // XP2 declaration 0x235cfa0
    static const char * GetTypeName();
    // XP2 declaration 0x235cfb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235cfc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x235d1d0
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x235d2a0
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    std::__1::string m_Value;  // offset 0x10
    std::__1::string m_RemoveValue;  // offset 0x28
};
}
#endif // XP2 scaffold
