#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_GovernorEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustCanFaithPurchaseDistricts final : public GameEffects::Effects::GovernorEffect {
    bool m_bFaithPurchaseDistricts;
public:
    // XP2 declaration 0x23ce440
    static const char * GetTypeName();
    // XP2 declaration 0x23ce450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ce460
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ce4c0
    virtual bool Apply(GameEffects::GovernorReference object);
    // XP2 declaration 0x23ce4f0
    virtual bool Remove(GameEffects::GovernorReference object);
};

} // namespace GameEffects::Effects
