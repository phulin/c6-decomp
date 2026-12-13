#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNeutralizeIndefinitely
namespace GameEffects::Effects {
class AdjustNeutralizeIndefinitely : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2435ef0
    virtual ~AdjustNeutralizeIndefinitely();  // virtual slot 0
    // XP2 declaration 0x2584530
    AdjustNeutralizeIndefinitely();
    // XP2 declaration 0x23a5600
    static const char * GetTypeName();
    // XP2 declaration 0x23a5610
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5620
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a5680
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23a56d0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    bool m_bNeutralizedIndefinitely;  // offset 0x8
};
}
#endif // XP2 scaffold
