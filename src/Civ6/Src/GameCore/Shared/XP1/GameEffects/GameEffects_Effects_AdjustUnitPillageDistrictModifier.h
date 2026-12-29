#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitPillageDistrictModifier final : public GameEffects::Effects::PlayerEffect {
    GameEffects::ModifierObjectReference m_Owner;
    int m_Amount;
public:
    // XP2 declaration 0x23a96c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a96d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a96e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a97c0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a97e0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
