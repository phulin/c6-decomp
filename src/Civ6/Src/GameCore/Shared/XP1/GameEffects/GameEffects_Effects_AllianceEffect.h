#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AllianceEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2597930
    AllianceEffect() = default;
    AllianceEffect(const GameEffects::Effects::AllianceEffect &);
    AllianceEffect(GameEffects::Effects::AllianceEffect &&);
    GameEffects::Effects::AllianceEffect & operator=(const GameEffects::Effects::AllianceEffect &);
    GameEffects::Effects::AllianceEffect & operator=(GameEffects::Effects::AllianceEffect &&);
    // XP2 declaration 0x24366a0
    virtual ~AllianceEffect() = default;
    // XP2 declaration 0x23a9f50
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Apply(GameEffects::PlayerReference, GameEffects::PlayerReference) = 0;
    // XP2 declaration 0x23a9fd0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Remove(GameEffects::PlayerReference, GameEffects::PlayerReference) = 0;
};

} // namespace GameEffects::Effects
