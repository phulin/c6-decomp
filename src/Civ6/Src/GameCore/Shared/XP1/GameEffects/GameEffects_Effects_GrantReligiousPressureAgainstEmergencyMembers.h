#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class GrantReligiousPressureVersusEmergencyMembers final : public GameEffects::Effects::CityEffect {
    GameEffects::ModifierObjectReference m_Owner;
    int m_Amount;
    int m_Range;
public:
    // XP2 declaration 0x23ae5d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae5e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ae5f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ae710
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23aea20
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x23aea30
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
