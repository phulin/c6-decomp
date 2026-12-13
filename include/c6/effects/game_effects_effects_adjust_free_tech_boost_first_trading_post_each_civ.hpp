#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv
namespace GameEffects::Effects {
class AdjustFreeTechBoostFirstTradingPostEachCiv : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2431d00
    virtual ~AdjustFreeTechBoostFirstTradingPostEachCiv();  // virtual slot 0
    // XP2 declaration 0x248ba80
    AdjustFreeTechBoostFirstTradingPostEachCiv();
    // XP2 declaration 0x234c7d0
    static const char * GetTypeName();
    // XP2 declaration 0x234c7e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c7f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234c870
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x234c890
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x234c8b0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
