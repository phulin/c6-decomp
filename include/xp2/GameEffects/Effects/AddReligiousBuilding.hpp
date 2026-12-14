#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BeliefEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddReligiousBuilding : public GameEffects::Effects::BeliefEffect {
public:
    // XP2 declaration 0x2344390
    static const char * GetTypeName();
    // XP2 declaration 0x23443a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430f10
    virtual ~AddReligiousBuilding();
    // XP2 declaration 0x246b010
    AddReligiousBuilding();
private:
    GameCore::BuildingTypes m_Building;  // 0x8
};

} // namespace xp2::GameEffects::Effects
