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
    // No separate body
    virtual bool Apply(GameEffects::DistrictReference) = 0;  // virtual slot 13
};
}
#endif // XP2 scaffold
