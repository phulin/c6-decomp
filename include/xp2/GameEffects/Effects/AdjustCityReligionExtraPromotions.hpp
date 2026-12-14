#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityReligionExtraPromotions : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2347980
    static const char * GetTypeName();
    // XP2 declaration 0x2347990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431460
    virtual ~AdjustCityReligionExtraPromotions();
    // XP2 declaration 0x2477f30
    AdjustCityReligionExtraPromotions();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
