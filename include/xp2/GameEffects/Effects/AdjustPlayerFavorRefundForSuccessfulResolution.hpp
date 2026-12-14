#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerFavorRefundForSuccessfulResolution : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3820
    static const char * GetTypeName();
    // XP2 declaration 0x23d3830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437e20
    virtual ~AdjustPlayerFavorRefundForSuccessfulResolution();
    // XP2 declaration 0x25ff570
    AdjustPlayerFavorRefundForSuccessfulResolution();
private:
    GameCore::ResolutionTypes m_eResolution;  // 0x8
    int m_iWhichEffect;  // 0xc
    int m_iPercent;  // 0x10
};

} // namespace xp2::GameEffects::Effects
