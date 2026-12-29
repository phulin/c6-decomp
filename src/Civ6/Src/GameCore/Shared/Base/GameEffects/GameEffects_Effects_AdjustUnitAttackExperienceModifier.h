#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitAttackExperienceModifier final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23553f0
    static const char * GetTypeName();
    // XP2 declaration 0x2355400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355410
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2355490
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23554b0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
