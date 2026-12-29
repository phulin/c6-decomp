#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Trade { class Route; }
namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_TradeRouteEffect.h"

namespace GameEffects::Effects {

class TradeRouteCancel final : public GameEffects::Effects::TradeRouteEffect {
    bool m_AffectOrigin;
    bool m_AffectDestination;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x23af610
    static const char * GetTypeName();
    // XP2 declaration 0x23af620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23af630
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23af640
    virtual bool Apply(GameCore::Trade::Route & route);
    // XP2 declaration 0x23af6a0
    virtual bool Remove(GameCore::Trade::Route & route);
};

} // namespace GameEffects::Effects
