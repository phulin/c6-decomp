#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGame final : public GameEffects::Effects::PlayerEffect {
    bool m_Enable;
public:
    // XP2 declaration 0x23d7bc0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7be0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7c40
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d7c70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
