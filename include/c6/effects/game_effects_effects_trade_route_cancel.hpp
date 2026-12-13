#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::TradeRouteCancel
namespace GameEffects::Effects {
class TradeRouteCancel : public GameEffects::Effects::TradeRouteEffect {
public:
    // XP2 declaration 0x2436ef0
    virtual ~TradeRouteCancel();  // virtual slot 0
    // XP2 declaration 0x25a3b00
    TradeRouteCancel();
    // XP2 declaration 0x23af610
    static const char * GetTypeName();
    // XP2 declaration 0x23af620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23af630
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23af640
    virtual bool Apply(GameCore::Trade::Route & route);  // virtual slot 13
    // XP2 declaration 0x23af6a0
    virtual bool Remove(GameCore::Trade::Route & route);  // virtual slot 14
private:
    bool m_AffectOrigin;  // offset 0x8
    bool m_AffectDestination;  // offset 0x9
    GameCore::YieldTypes m_Yield;  // offset 0xc
    int m_Amount;  // offset 0x10
};
}
#endif // XP2 scaffold
