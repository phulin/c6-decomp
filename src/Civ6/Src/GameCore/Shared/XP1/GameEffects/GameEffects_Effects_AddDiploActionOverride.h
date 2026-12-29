#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AddDiploActionOverride final : public GameEffects::Effects::PlayerEffect {
    GameCore::AI::DiplomaticActions m_eAction;
    GameCore::CivicTypes m_eCivic;
    GameCore::TechTypes m_eTech;
public:
    // XP2 declaration 0x23a09f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a0a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a0a10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a0af0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a0b20
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a0b30
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
