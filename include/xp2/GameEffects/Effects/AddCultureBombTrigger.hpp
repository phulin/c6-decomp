#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddCultureBombTrigger : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23439e0
    static const char * GetTypeName();
    // XP2 declaration 0x23439f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430e50
    virtual ~AddCultureBombTrigger();
    // XP2 declaration 0x2468ff0
    AddCultureBombTrigger();
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x8
    GameCore::DistrictTypes m_eDistrict;  // 0xc
    GameCore::ImprovementTypes m_eImprovement;  // 0x10
    bool m_bCaptureOwned;  // 0x14
};

} // namespace xp2::GameEffects::Effects
