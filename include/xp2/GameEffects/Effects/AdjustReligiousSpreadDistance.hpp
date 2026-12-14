#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BeliefEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustReligiousSpreadDistance : public GameEffects::Effects::BeliefEffect {
public:
    // XP2 declaration 0x2353ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2353ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432900
    virtual ~AdjustReligiousSpreadDistance();
    // XP2 declaration 0x24a9f00
    AdjustReligiousSpreadDistance();
private:
    int m_iDistanceChange;  // 0x8
};

} // namespace xp2::GameEffects::Effects
