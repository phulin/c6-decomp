#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerGreatPersonFavorModifier final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23d3b50
    static const char * GetTypeName();
    // XP2 declaration 0x23d3b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3b70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d3bf0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3c20
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3c50
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
