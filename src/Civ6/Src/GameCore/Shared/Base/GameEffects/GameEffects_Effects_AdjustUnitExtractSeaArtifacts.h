#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitExtractSeaArtifacts final : public GameEffects::Effects::UnitEffect {
    bool m_Extract;
public:
    // XP2 declaration 0x2357680
    static const char * GetTypeName();
    // XP2 declaration 0x2357690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23576a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357700
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2357720
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
