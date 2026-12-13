#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AllianceEffect
namespace GameEffects::Effects {
class AllianceEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2597930
    AllianceEffect();
    // No separate body
    AllianceEffect(const GameEffects::Effects::AllianceEffect &);
    // No separate body
    AllianceEffect(GameEffects::Effects::AllianceEffect &&);
    // No separate body
    GameEffects::Effects::AllianceEffect & operator=(const GameEffects::Effects::AllianceEffect &);
    // No separate body
    GameEffects::Effects::AllianceEffect & operator=(GameEffects::Effects::AllianceEffect &&);
    // XP2 declaration 0x24366a0
    virtual ~AllianceEffect();  // virtual slot 0
    // XP2 declaration 0x23a9f50  stock effect-adapter
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // No separate body
    virtual bool Apply(GameEffects::PlayerReference, GameEffects::PlayerReference) = 0;  // virtual slot 13
    // XP2 declaration 0x23a9fd0  stock effect-adapter
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // No separate body
    virtual bool Remove(GameEffects::PlayerReference, GameEffects::PlayerReference) = 0;  // virtual slot 14
};
}
#endif // XP2 scaffold
