#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGameSameReligion final : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2356ef0
    static const char * GetTypeName();
    // XP2 declaration 0x2356f00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2356f10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2356f30
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2356f50
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
