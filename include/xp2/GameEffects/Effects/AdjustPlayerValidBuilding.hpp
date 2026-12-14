#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerValidBuilding : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2352050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432610
    virtual ~AdjustPlayerValidBuilding();
private:
    GameCore::BuildingTypes m_Building;  // 0x8
    GameCore::BuildingTypes m_BuildingToReplace;  // 0xc
};

} // namespace xp2::GameEffects::Effects
