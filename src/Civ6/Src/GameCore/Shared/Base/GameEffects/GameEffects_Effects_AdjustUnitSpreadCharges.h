#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitSpreadCharges final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x235b560
    static const char * GetTypeName();
    // XP2 declaration 0x235b570
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235b650
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x235b680
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x235b580
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235b6c0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235b700
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
