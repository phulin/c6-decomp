#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BeliefEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddReligiousUnit : public GameEffects::Effects::BeliefEffect {
public:
    // XP2 declaration 0x23445f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430f50
    virtual ~AddReligiousUnit();
    // XP2 declaration 0x246baf0
    AddReligiousUnit();
private:
    GameCore::UnitTypes m_Unit;  // 0x8
};

} // namespace xp2::GameEffects::Effects
