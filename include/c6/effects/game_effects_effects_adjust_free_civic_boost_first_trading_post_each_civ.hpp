#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv
namespace GameEffects::Effects {
class AdjustFreeCivicBoostFirstTradingPostEachCiv : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2431cc0
    virtual ~AdjustFreeCivicBoostFirstTradingPostEachCiv();  // virtual slot 0
    // XP2 declaration 0x248afc0
    AdjustFreeCivicBoostFirstTradingPostEachCiv();
    // XP2 declaration 0x234c5f0
    static const char * GetTypeName();
    // XP2 declaration 0x234c600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c610
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234c690
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x234c6b0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x234c6d0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
