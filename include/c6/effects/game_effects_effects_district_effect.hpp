#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DistrictEffect
namespace GameEffects::Effects {
class DistrictEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2480e50
    DistrictEffect();
    // No separate body
    DistrictEffect(const GameEffects::Effects::DistrictEffect &);
    // No separate body
    DistrictEffect(GameEffects::Effects::DistrictEffect &&);
    // No separate body
    GameEffects::Effects::DistrictEffect & operator=(const GameEffects::Effects::DistrictEffect &);
    // No separate body
    GameEffects::Effects::DistrictEffect & operator=(GameEffects::Effects::DistrictEffect &&);
    // XP2 declaration 0x2434260
    virtual ~DistrictEffect();  // virtual slot 0
    // XP2 declaration 0x2369460  stock effect-adapter
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // No separate body
    virtual bool Apply(GameEffects::DistrictReference) = 0;  // virtual slot 13
    // XP2 declaration 0x23694a0  stock effect-adapter
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // XP2 declaration 0x23694e0
    virtual bool Remove(GameEffects::DistrictReference district);  // virtual slot 14
};
}
#endif // XP2 scaffold
