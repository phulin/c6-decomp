#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictExtraRegionalRange : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234a580
    static const char * GetTypeName();
    // XP2 declaration 0x234a590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431900
    virtual ~AdjustDistrictExtraRegionalRange();
    // XP2 declaration 0x2482930
    AdjustDistrictExtraRegionalRange();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
