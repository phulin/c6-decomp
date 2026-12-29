#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Trade { class Route; }
namespace GameEffects { struct EffectParameters; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class TradeRouteEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2592790
    TradeRouteEffect() = default;
    TradeRouteEffect(const GameEffects::Effects::TradeRouteEffect &);
    TradeRouteEffect(GameEffects::Effects::TradeRouteEffect &&);
    GameEffects::Effects::TradeRouteEffect & operator=(const GameEffects::Effects::TradeRouteEffect &);
    GameEffects::Effects::TradeRouteEffect & operator=(GameEffects::Effects::TradeRouteEffect &&);
    // XP2 declaration 0x2436f10
    virtual ~TradeRouteEffect() = default;
    // XP2 declaration 0x23af6b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23af6c0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Apply(GameCore::Trade::Route &) = 0;
    // XP2 declaration 0x23af700
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Remove(GameCore::Trade::Route &) = 0;
};

} // namespace GameEffects::Effects
