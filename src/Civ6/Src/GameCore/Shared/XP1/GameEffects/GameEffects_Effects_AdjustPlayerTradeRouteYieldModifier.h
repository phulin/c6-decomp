#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerTradeRouteYieldModifier final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    bool b_AffectsOrigin;
    bool b_AffectsDestination;
    GameCore::YieldTypes m_YieldType;
public:
    // XP2 declaration 0x23a8000
    static const char * GetTypeName();
    // XP2 declaration 0x23a8010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a8020
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a8130
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a8200
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
