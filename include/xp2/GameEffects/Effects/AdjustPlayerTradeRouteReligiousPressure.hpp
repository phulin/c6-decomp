#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteReligiousPressure : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d57a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d57b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438120
    virtual ~AdjustPlayerTradeRouteReligiousPressure();
    // XP2 declaration 0x2607720
    AdjustPlayerTradeRouteReligiousPressure();
private:
    int m_Amount;  // 0x8
    bool b_AffectsOrigin;  // 0xc
    bool b_AffectsDestination;  // 0xd
};

} // namespace xp2::GameEffects::Effects
