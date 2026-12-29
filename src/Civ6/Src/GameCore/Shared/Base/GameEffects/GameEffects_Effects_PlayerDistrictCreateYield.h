#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class PlayerDistrictCreateYield final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    GameCore::DistrictTypes m_DistrictType;
    int m_Amount;
    bool m_YieldBasedOnAppeal;
    bool m_MustReplaceImprovement;
    GameCore::ImprovementTypes m_ImprovementType;
public:
    // XP2 declaration 0x2370b40
    static const char * GetTypeName();
    // XP2 declaration 0x2370b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370bc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2370d60
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2370da0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
