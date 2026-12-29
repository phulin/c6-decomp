#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerSkipFreeCityStepModifier final : public GameEffects::Effects::PlayerEffect {
    bool m_Skip;
public:
    // XP2 declaration 0x23d5030
    static const char * GetTypeName();
    // XP2 declaration 0x23d5040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d5050
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d50b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d50e0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
