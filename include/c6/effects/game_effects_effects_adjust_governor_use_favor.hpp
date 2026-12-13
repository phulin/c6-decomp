#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorUseFavor
namespace GameEffects::Effects {
class AdjustGovernorUseFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2437a20
    virtual ~AdjustGovernorUseFavor();  // virtual slot 0
    // XP2 declaration 0x25f4db0
    AdjustGovernorUseFavor();
    // XP2 declaration 0x23d0f80
    static const char * GetTypeName();
    // XP2 declaration 0x23d0f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d1070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23d1160
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23d1220
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    GameCore::GovernorTypes m_GovernorType;  // offset 0x8
    bool m_bNeutralize;  // offset 0xc
    int m_iFavorAmount;  // offset 0x10
};
}
#endif // XP2 scaffold
