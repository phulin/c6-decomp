#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerGovernorPoints final : public GameEffects::Effects::PlayerEffect {
    int m_iGovernorPointDelta;
public:
    // XP2 declaration 0x23a76c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a76d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a76e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a7760
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a7780
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
