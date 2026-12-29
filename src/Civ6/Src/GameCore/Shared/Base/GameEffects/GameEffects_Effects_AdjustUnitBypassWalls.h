#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitBypassWalls final : public GameEffects::Effects::UnitEffect {
    bool m_Enable;
public:
    // XP2 declaration 0x2355a40
    static const char * GetTypeName();
    // XP2 declaration 0x2355a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355a60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2355ac0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2355ae0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
