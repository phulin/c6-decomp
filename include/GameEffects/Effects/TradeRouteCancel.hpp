#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class TradeRouteCancel : public GameEffects::Effects::TradeRouteEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using GameEffects::Effects::TradeRouteEffect::Apply;
    using GameEffects::Effects::TradeRouteEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::Trade::Route&) override;
    bool Remove(GameCore::Trade::Route&) override;
    ~TradeRouteCancel() override;
    explicit TradeRouteCancel(Simulation::Modifiers::WorldBindings&);
private:
    Simulation::Modifiers::WorldBindings& data_;
    bool m_AffectOrigin;  // 0x8
    bool m_AffectDestination;  // 0x9
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace GameEffects::Effects
