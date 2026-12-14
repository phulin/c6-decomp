#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictPrereq : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d0050
    static const char * GetTypeName();
    // XP2 declaration 0x23d0060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24378b0
    virtual ~AdjustDistrictPrereq();
    // XP2 declaration 0x25f1580
    AdjustDistrictPrereq();
private:
    GameCore::CivicTypes m_eCivic;  // 0x8
    GameCore::DistrictTypes m_eDistrict;  // 0xc
    GameCore::TechTypes m_eTech;  // 0x10
};

} // namespace xp2::GameEffects::Effects
