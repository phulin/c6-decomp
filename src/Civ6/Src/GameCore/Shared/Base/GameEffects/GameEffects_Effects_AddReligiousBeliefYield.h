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

class AddReligiousBeliefYield final : public GameEffects::Effects::PlayerEffect {
    GameCore::BeliefYieldTypes m_BeliefYieldType;
    GameCore::YieldTypes m_YieldType;
    int m_iAmount;
    int m_iPerXItems;
    GameCore::DistrictTypes m_DistrictType;
public:
    // XP2 declaration 0x2344160
    static const char * GetTypeName();
    // XP2 declaration 0x2344170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2344180
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2344340
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2344370
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2344380
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
