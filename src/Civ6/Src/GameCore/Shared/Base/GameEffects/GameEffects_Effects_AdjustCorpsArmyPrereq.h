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

class AdjustCorpsArmyPrereq final : public GameEffects::Effects::PlayerEffect {
    bool m_bCorps;
    GameCore::DomainTypes m_eDomain;
    GameCore::CivicTypes m_eCivic;
    GameCore::TechTypes m_eTech;
public:
    // XP2 declaration 0x2349bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2349bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349bd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2349d20
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2349d90
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2349da0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
