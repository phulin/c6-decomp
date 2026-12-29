#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerEraScore final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
    int m_iMinScore;
public:
    // XP2 declaration 0x23a5c80
    static const char * GetTypeName();
    // XP2 declaration 0x23a5c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5ca0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a5d70
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a5dc0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
