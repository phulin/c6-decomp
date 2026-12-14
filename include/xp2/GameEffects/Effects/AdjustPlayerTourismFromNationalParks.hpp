#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTourismFromNationalParks : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a7f00
    static const char * GetTypeName();
    // XP2 declaration 0x23a7f10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436350
    virtual ~AdjustPlayerTourismFromNationalParks();
    // XP2 declaration 0x2590190
    AdjustPlayerTourismFromNationalParks();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
