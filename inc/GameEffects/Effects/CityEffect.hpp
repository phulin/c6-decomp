#pragma once

#include "Libraries.hpp"

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class CityEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2468510
    CityEffect() = default;
    CityEffect(const GameEffects::Effects::CityEffect &);
    CityEffect(GameEffects::Effects::CityEffect &&);
    GameEffects::Effects::CityEffect & operator=(const GameEffects::Effects::CityEffect &);
    GameEffects::Effects::CityEffect & operator=(GameEffects::Effects::CityEffect &&);
    // XP2 declaration 0x2433b90
    virtual ~CityEffect() = default;
    // XP2 declaration 0x235eb40
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Apply(GameEffects::CityReference) = 0;
    // XP2 declaration 0x235eb80
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x235ebc0
    virtual bool Remove(GameEffects::CityReference city);
};

} // namespace GameEffects::Effects
