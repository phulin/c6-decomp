#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBuildingHousing : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2344ea0
    static const char * GetTypeName();
    // XP2 declaration 0x2344eb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431030
    virtual ~AdjustBuildingHousing();
    // XP2 declaration 0x246e090
    AdjustBuildingHousing();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
