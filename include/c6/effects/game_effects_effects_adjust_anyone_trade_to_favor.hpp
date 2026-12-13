#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAnyoneTradeToFavor
namespace GameEffects::Effects {
class AdjustAnyoneTradeToFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2437470
    virtual ~AdjustAnyoneTradeToFavor();  // virtual slot 0
    // XP2 declaration 0x25e5ef0
    AdjustAnyoneTradeToFavor();
    // XP2 declaration 0x23cdbf0
    static const char * GetTypeName();
    // XP2 declaration 0x23cdc00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cdc10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23cdca0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23cdcc0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    int m_iAmount;  // offset 0x8
};
}
#endif // XP2 scaffold
