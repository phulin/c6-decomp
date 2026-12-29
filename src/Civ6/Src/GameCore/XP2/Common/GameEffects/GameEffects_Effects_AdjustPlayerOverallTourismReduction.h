#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerOverallTourismReduction final : public GameEffects::Effects::PlayerEffect {
    int m_iModifier;
public:
    // XP2 declaration 0x23d3ef0
    static const char * GetTypeName();
    // XP2 declaration 0x23d3f00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3f10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d3f90
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3fb0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
