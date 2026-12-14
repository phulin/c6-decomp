#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class TradeRouteCancel : public GameEffects::Effects::TradeRouteEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using TradeRouteEffect::Apply;
    using TradeRouteEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::trade::Route&) override;
    bool Remove(c6::trade::Route&) override;
    ~TradeRouteCancel() override;
    explicit TradeRouteCancel(c6::modifiers::WorldBindings&);
private:
    c6::modifiers::WorldBindings& data_;
    bool m_AffectOrigin;  // 0x8
    bool m_AffectDestination;  // 0x9
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace GameEffects::Effects
