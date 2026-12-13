#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAnyonePlunderFavor
namespace GameEffects::Effects {
class AdjustAnyonePlunderFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2437450
    virtual ~AdjustAnyonePlunderFavor();  // virtual slot 0
    // XP2 declaration 0x25e5990
    AdjustAnyonePlunderFavor();
    // XP2 declaration 0x23cdb00
    static const char * GetTypeName();
    // XP2 declaration 0x23cdb10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cdb20
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23cdbb0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23cdbd0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    int m_iAmount;  // offset 0x8
};
}
#endif // XP2 scaffold
