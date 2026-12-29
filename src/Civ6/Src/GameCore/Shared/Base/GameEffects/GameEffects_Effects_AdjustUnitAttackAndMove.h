#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitAttackAndMove final : public GameEffects::Effects::UnitEffect {
    bool m_CanMove;
public:
    // XP2 declaration 0x2355330
    static const char * GetTypeName();
    // XP2 declaration 0x2355340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355350
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23553b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23553d0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
