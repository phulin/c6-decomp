#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AssignPlayerProperty
namespace GameEffects::Effects {
class AssignPlayerProperty : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2433a50
    // XP2 declaration 0x2433a80
    virtual ~AssignPlayerProperty();  // virtual slot 0
    // XP2 declaration 0x24d01d0
    AssignPlayerProperty();
    // XP2 declaration 0x235db70
    static const char * GetTypeName();
    // XP2 declaration 0x235db80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235db90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x235dda0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x235de80
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    std::__1::string m_Value;  // offset 0x10
    std::__1::string m_RemoveValue;  // offset 0x28
};
}
#endif // XP2 scaffold
