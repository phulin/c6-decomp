#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustDisableInfluence final : public GameEffects::Effects::PlayerEffect {
    bool m_bDisable;
public:
    // XP2 declaration 0x23a4730
    static const char * GetTypeName();
    // XP2 declaration 0x23a4740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a4750
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a47b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a47d0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a4800
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
