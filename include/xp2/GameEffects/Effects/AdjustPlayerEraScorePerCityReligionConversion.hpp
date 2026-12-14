#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerCityReligionConversion : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a61b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a61c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436050
    virtual ~AdjustPlayerEraScorePerCityReligionConversion();
    // XP2 declaration 0x2588050
    AdjustPlayerEraScorePerCityReligionConversion();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
