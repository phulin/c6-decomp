#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitCannotAttack final : public GameEffects::Effects::UnitEffect {
    bool m_Disable;
public:
    // XP2 declaration 0x2355b10
    static const char * GetTypeName();
    // XP2 declaration 0x2355b20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355b30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2355b90
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2355bb0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
