#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorEffect
namespace GameEffects::Effects {
class GovernorEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x25834f0
    GovernorEffect();
    // No separate body
    GovernorEffect(const GameEffects::Effects::GovernorEffect &);
    // No separate body
    GovernorEffect(GameEffects::Effects::GovernorEffect &&);
    // No separate body
    GameEffects::Effects::GovernorEffect & operator=(const GameEffects::Effects::GovernorEffect &);
    // No separate body
    GameEffects::Effects::GovernorEffect & operator=(GameEffects::Effects::GovernorEffect &&);
    // XP2 declaration 0x2436d00
    virtual ~GovernorEffect();  // virtual slot 0
    // XP2 declaration 0x23adf00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23adf10  stock effect-adapter
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // No separate body
    virtual bool Apply(GameEffects::GovernorReference) = 0;  // virtual slot 13
    // XP2 declaration 0x23adf50  stock effect-adapter
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // No separate body
    virtual bool Remove(GameEffects::GovernorReference) = 0;  // virtual slot 14
};
}
#endif // XP2 scaffold
