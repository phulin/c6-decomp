#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AssignGameProperty
namespace GameEffects::Effects {
class AssignGameProperty : public GameEffects::Effects::GameEffect {
public:
    // XP2 declaration 0x2433a00
    // XP2 declaration 0x2433a30
    virtual ~AssignGameProperty();  // virtual slot 0
    // XP2 declaration 0x24cfc50
    AssignGameProperty();
    // XP2 declaration 0x235d780
    static const char * GetTypeName();
    // XP2 declaration 0x235d790
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235d7a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x235d9b0
    virtual bool Apply(GameEffects::GameReference object);  // virtual slot 13
    // XP2 declaration 0x235da80
    virtual bool Remove(GameEffects::GameReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    std::__1::string m_Value;  // offset 0x10
    std::__1::string m_RemoveValue;  // offset 0x28
};
}
#endif // XP2 scaffold
