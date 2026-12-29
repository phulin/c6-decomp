#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerEraScorePerAerodromeBuildingConstructed final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a5e20
    static const char * GetTypeName();
    // XP2 declaration 0x23a5e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5e40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a5ec0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a5f00
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
