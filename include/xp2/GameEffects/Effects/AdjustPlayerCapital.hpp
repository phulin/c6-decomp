#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerCapital : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3180
    static const char * GetTypeName();
    // XP2 declaration 0x23d3190
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437d60
    virtual ~AdjustPlayerCapital();
    // XP2 declaration 0x25fd9d0
    AdjustPlayerCapital();
private:
    GameCore::DistrictTypes m_MoveCapitalDistrict;  // 0x8
    GameCore::ProjectTypes m_MoveCapitalProject;  // 0xc
};

} // namespace xp2::GameEffects::Effects
