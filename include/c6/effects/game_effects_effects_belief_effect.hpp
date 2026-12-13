#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::BeliefEffect
namespace GameEffects::Effects {
class BeliefEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x246b030
    BeliefEffect();
    // No separate body
    BeliefEffect(const GameEffects::Effects::BeliefEffect &);
    // No separate body
    BeliefEffect(GameEffects::Effects::BeliefEffect &&);
    // No separate body
    GameEffects::Effects::BeliefEffect & operator=(const GameEffects::Effects::BeliefEffect &);
    // No separate body
    GameEffects::Effects::BeliefEffect & operator=(GameEffects::Effects::BeliefEffect &&);
    // XP2 declaration 0x2433b60
    virtual ~BeliefEffect();  // virtual slot 0
    // No separate body
    virtual bool Apply(GameEffects::BeliefReference) = 0;  // virtual slot 13
};
}
#endif // XP2 scaffold
