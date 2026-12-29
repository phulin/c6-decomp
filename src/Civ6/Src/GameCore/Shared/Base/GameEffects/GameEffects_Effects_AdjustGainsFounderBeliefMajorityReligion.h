#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustGainsFounderBeliefMajorityReligion final : public GameEffects::Effects::PlayerEffect {
    bool m_Enable;
public:
    // XP2 declaration 0x234caa0
    static const char * GetTypeName();
    // XP2 declaration 0x234cab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234cac0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234cb20
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234cb40
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
