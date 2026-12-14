#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllBuildingsPurchaseCost : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a17c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a17d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435830
    virtual ~AdjustAllBuildingsPurchaseCost();
    // XP2 declaration 0x2574170
    AdjustAllBuildingsPurchaseCost();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
