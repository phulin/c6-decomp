#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::ActivateVolcanoes
namespace GameEffects::Effects {
class ActivateVolcanoes : public GameEffects::Effects::GameEffect {
public:
    // XP2 declaration 0x2437250
    virtual ~ActivateVolcanoes();  // virtual slot 0
    // XP2 declaration 0x25e13a0
    ActivateVolcanoes();
    // XP2 declaration 0x23cc680
    static const char * GetTypeName();
    // XP2 declaration 0x23cc690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cc6a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23cc730
    virtual bool Apply(GameEffects::GameReference object);  // virtual slot 13
    // XP2 declaration 0x23cc7d0
    virtual bool Remove(GameEffects::GameReference object);  // virtual slot 14
private:
    int m_Percentage;  // offset 0x8
};
}
#endif // XP2 scaffold
