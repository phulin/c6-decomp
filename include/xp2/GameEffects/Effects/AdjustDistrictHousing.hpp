#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictHousing : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234a780
    static const char * GetTypeName();
    // XP2 declaration 0x234a790
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431940
    virtual ~AdjustDistrictHousing();
    // XP2 declaration 0x24833f0
    AdjustDistrictHousing();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
