#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerEmergencyFavorModifier final : public GameEffects::Effects::PlayerEffect {
    bool m_AffectsTarget;
    bool m_AffectsMember;
    int m_iAmount;
public:
    // XP2 declaration 0x23d3410
    static const char * GetTypeName();
    // XP2 declaration 0x23d3420
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3430
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d3510
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3570
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d35d0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
