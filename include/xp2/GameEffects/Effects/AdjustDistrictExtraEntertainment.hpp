#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictExtraEntertainment : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234a3c0
    static const char * GetTypeName();
    // XP2 declaration 0x234a3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24318c0
    virtual ~AdjustDistrictExtraEntertainment();
    // XP2 declaration 0x2481e70
    AdjustDistrictExtraEntertainment();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
