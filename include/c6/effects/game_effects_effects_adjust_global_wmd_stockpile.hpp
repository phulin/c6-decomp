#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGlobalWMDStockpile
namespace GameEffects::Effects {
class AdjustGlobalWMDStockpile : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2437950
    virtual ~AdjustGlobalWMDStockpile();  // virtual slot 0
    // XP2 declaration 0x25f3080
    AdjustGlobalWMDStockpile();
    // XP2 declaration 0x23d0560
    static const char * GetTypeName();
    // XP2 declaration 0x23d0570
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d0610
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23d06c0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23d08e0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    bool m_bTargetOnly;  // offset 0x8
    int m_iAmount;  // offset 0xc
};
}
#endif // XP2 scaffold
