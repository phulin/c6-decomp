#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTourismBombDistrict : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d7080
    static const char * GetTypeName();
    // XP2 declaration 0x23d7090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24383a0
    virtual ~AdjustTourismBombDistrict();
    // XP2 declaration 0x260e2a0
    AdjustTourismBombDistrict();
private:
    GameCore::DistrictTypes m_eDistrictType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
