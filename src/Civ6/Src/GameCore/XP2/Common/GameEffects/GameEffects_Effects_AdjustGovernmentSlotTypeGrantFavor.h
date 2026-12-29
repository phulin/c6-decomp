#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustGovernmentSlotTypeGrantFavor final : public GameEffects::Effects::PlayerEffect {
    GameCore::GovernmentSlotTypes m_GovernmentSlotType;
    int m_Amount;
public:
    // XP2 declaration 0x23d08f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d0900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d0910
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d09d0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d0a00
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
