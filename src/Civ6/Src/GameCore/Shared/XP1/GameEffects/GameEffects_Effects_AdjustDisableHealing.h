#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustDisableHealing final : public GameEffects::Effects::PlayerEffect {
    bool m_bDisable;
    bool m_bForeign;
public:
    // XP2 declaration 0x23a45e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a45f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a4600
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a4690
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a46d0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a4720
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
