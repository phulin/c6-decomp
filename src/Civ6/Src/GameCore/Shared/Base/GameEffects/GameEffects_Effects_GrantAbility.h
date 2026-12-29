#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantAbility final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitAbilityTypes m_Ability;
public:
    // XP2 declaration 0x2369910
    static const char * GetTypeName();
    // XP2 declaration 0x2369920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369930
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23699a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23699c0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
