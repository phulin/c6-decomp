#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerRockBandUnitAlbumSales : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d4a20
    static const char * GetTypeName();
    // XP2 declaration 0x23d4a30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437fa0
    virtual ~AdjustPlayerRockBandUnitAlbumSales();
    // XP2 declaration 0x2603620
    AdjustPlayerRockBandUnitAlbumSales();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
