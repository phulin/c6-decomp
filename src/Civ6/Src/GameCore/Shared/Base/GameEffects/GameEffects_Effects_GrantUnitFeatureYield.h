#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantUnitFeatureYield final : public GameEffects::Effects::UnitEffect {
    GameCore::FeatureTypes m_FeatureType;
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
public:
    // XP2 declaration 0x236dd80
    static const char * GetTypeName();
    // XP2 declaration 0x236dd90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236dda0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236de90
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236df90
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
