#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitParadropAbility final : public GameEffects::Effects::UnitEffect {
    bool m_CanParadrop;
public:
    // XP2 declaration 0x23a95f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9610
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a9670
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23a9690
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
