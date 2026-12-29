#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantUnitTypeUnlimitedPromotionChoices final : public GameEffects::Effects::PlayerEffect {
    GameCore::UnitTypes m_UnitType;
public:
    // XP2 declaration 0x236e7b0
    static const char * GetTypeName();
    // XP2 declaration 0x236e7c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236e800
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236e870
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236e890
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
