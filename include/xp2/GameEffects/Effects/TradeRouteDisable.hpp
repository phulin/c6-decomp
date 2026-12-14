#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class TradeRouteDisable : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23dd900
    static const char * GetTypeName();
    // XP2 declaration 0x23dd910
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438c60
    virtual ~TradeRouteDisable();
    // XP2 declaration 0x2621740
    TradeRouteDisable();
private:
    bool m_DisableInternationalMajor;  // 0x8
    bool m_DisableInternationalMinor;  // 0x9
    bool m_DisableDomestic;  // 0xa
};

} // namespace xp2::GameEffects::Effects
