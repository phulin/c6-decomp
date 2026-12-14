#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictAddNavalUnit : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cfbe0
    static const char * GetTypeName();
    // XP2 declaration 0x23cfbf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437830
    virtual ~AdjustDistrictAddNavalUnit();
    // XP2 declaration 0x25f0000
    AdjustDistrictAddNavalUnit();
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x8
};

} // namespace xp2::GameEffects::Effects
