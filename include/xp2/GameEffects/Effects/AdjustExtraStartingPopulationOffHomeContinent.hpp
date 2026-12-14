#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustExtraStartingPopulationOffHomeContinent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a5040
    static const char * GetTypeName();
    // XP2 declaration 0x23a5050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435e70
    virtual ~AdjustExtraStartingPopulationOffHomeContinent();
    // XP2 declaration 0x2582f70
    AdjustExtraStartingPopulationOffHomeContinent();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
