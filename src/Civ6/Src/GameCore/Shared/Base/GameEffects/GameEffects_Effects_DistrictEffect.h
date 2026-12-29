#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class DistrictEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2480e50
    DistrictEffect() = default;
    DistrictEffect(const GameEffects::Effects::DistrictEffect &);
    DistrictEffect(GameEffects::Effects::DistrictEffect &&);
    GameEffects::Effects::DistrictEffect & operator=(const GameEffects::Effects::DistrictEffect &);
    GameEffects::Effects::DistrictEffect & operator=(GameEffects::Effects::DistrictEffect &&);
    // XP2 declaration 0x2434260
    virtual ~DistrictEffect() = default;
    // XP2 declaration 0x2369460
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Apply(GameEffects::DistrictReference) = 0;
    // XP2 declaration 0x23694a0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23694e0
    virtual bool Remove(GameEffects::DistrictReference district);
};

} // namespace GameEffects::Effects
