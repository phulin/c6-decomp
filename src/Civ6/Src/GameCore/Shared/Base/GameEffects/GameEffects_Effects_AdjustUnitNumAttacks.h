#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitNumAttacks final : public GameEffects::Effects::UnitEffect {
    int m_iNumAttacks;
public:
    // XP2 declaration 0x2359de0
    static const char * GetTypeName();
    // XP2 declaration 0x2359df0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359e00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2359e80
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2359ea0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
