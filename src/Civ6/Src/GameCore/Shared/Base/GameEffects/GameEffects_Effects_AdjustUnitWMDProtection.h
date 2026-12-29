#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitWMDProtection final : public GameEffects::Effects::UnitEffect {
    int m_iBlastResistance;
    int m_iFalloutResistance;
public:
    // XP2 declaration 0x235bf30
    static const char * GetTypeName();
    // XP2 declaration 0x235bf40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235bfe0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235c0b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235c0f0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
