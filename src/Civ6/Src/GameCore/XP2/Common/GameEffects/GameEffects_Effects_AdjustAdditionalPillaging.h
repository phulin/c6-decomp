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

class AdjustAdditionalPillaging final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    GameCore::DistrictTypes m_DistrictType;
    GameCore::ImprovementTypes m_ImprovementType;
    GameCore::PlunderTypes m_PlunderType;
public:
    // XP2 declaration 0x23cccc0
    static const char * GetTypeName();
    // XP2 declaration 0x23cccd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ccce0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cce50
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cce70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
