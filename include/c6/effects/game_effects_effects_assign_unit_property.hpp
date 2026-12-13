#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AssignUnitProperty
namespace GameEffects::Effects {
class AssignUnitProperty : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2433aa0
    // XP2 declaration 0x2433ad0
    virtual ~AssignUnitProperty();  // virtual slot 0
    // XP2 declaration 0x24d0750
    AssignUnitProperty();
    // XP2 declaration 0x235df80
    static const char * GetTypeName();
    // XP2 declaration 0x235df90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235dfa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x235e1b0
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x235e280
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    std::__1::string m_Value;  // offset 0x10
    std::__1::string m_RemoveValue;  // offset 0x28
};
}
#endif // XP2 scaffold
