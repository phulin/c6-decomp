#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerImprovedRouteLevel final : public GameEffects::Effects::PlayerEffect {
    int m_iImprovedRouteLevel;
public:
    // XP2 declaration 0x234ebd0
    static const char * GetTypeName();
    // XP2 declaration 0x234ebe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234ebf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234ec70
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234ec90
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
