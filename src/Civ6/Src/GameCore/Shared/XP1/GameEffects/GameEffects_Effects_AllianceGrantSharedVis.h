#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AllianceGrantSharedVis final : public GameEffects::Effects::AllianceEffect {
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x23aa050
    static const char * GetTypeName();
    // XP2 declaration 0x23aa060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aa070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aa0d0
    virtual bool Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb);
    // XP2 declaration 0x23aa150
    virtual bool Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb);
};

} // namespace GameEffects::Effects
