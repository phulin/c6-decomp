#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitAdvancedCoastalRaid final : public GameEffects::Effects::UnitEffect {
    bool m_UseAdvancedCoastalRaid;
public:
    // XP2 declaration 0x23d75f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7610
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7670
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d76a0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
