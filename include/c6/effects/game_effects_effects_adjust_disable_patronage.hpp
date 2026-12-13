#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDisablePatronage
namespace GameEffects::Effects {
class AdjustDisablePatronage : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2435da0
    virtual ~AdjustDisablePatronage();  // virtual slot 0
    // XP2 declaration 0x25813d0
    AdjustDisablePatronage();
    // XP2 declaration 0x23a4810
    static const char * GetTypeName();
    // XP2 declaration 0x23a4820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a4830
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a48d0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23a48f0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x23a4920
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    bool m_bDisable;  // offset 0x8
    GameCore::YieldTypes m_Yield;  // offset 0xc
};
}
#endif // XP2 scaffold
