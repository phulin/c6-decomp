#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantYieldBasedOnCurrentYieldRate final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_YieldToGrant;
    GameCore::YieldTypes m_YieldToBaseOn;
    GameEffects::ArgumentNumeric m_Multiplier;
public:
    // XP2 declaration 0x236ed60
    static const char * GetTypeName();
    // XP2 declaration 0x236ed70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ed80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236ee80
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236eef0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236ef00
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
