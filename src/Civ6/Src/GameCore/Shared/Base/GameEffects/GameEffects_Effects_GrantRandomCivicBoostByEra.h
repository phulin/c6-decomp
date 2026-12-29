#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantRandomCivicBoostByEra final : public GameEffects::Effects::PlayerEffect {
    GameCore::EraTypes m_StartEra;
    GameCore::EraTypes m_EndEra;
    int m_Amount;
public:
    // XP2 declaration 0x236c920
    static const char * GetTypeName();
    // XP2 declaration 0x236c930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c9d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236cac0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236caf0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236cb00
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
