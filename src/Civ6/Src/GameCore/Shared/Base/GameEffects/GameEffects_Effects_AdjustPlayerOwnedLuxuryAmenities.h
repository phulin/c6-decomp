#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerOwnedLuxuryAmenities final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x234f8c0
    static const char * GetTypeName();
    // XP2 declaration 0x234f8d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234f8e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234f960
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234f980
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
