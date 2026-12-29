#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustForbidLandRoute final : public GameEffects::Effects::PlayerEffect {
    bool m_Domestic;
public:
    // XP2 declaration 0x234c500
    static const char * GetTypeName();
    // XP2 declaration 0x234c510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c520
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234c580
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c5b0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c5e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
