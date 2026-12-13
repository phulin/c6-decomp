#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::TradeRouteEffect
namespace GameEffects::Effects {
class TradeRouteEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2592790
    TradeRouteEffect();
    // No separate body
    TradeRouteEffect(const GameEffects::Effects::TradeRouteEffect &);
    // No separate body
    TradeRouteEffect(GameEffects::Effects::TradeRouteEffect &&);
    // No separate body
    GameEffects::Effects::TradeRouteEffect & operator=(const GameEffects::Effects::TradeRouteEffect &);
    // No separate body
    GameEffects::Effects::TradeRouteEffect & operator=(GameEffects::Effects::TradeRouteEffect &&);
    // XP2 declaration 0x2436f10
    virtual ~TradeRouteEffect();  // virtual slot 0
    // XP2 declaration 0x23af6b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23af6c0  stock effect-adapter
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // No separate body
    virtual bool Apply(GameCore::Trade::Route &) = 0;  // virtual slot 13
    // XP2 declaration 0x23af700  stock effect-adapter
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // No separate body
    virtual bool Remove(GameCore::Trade::Route &) = 0;  // virtual slot 14
};
}
#endif // XP2 scaffold
