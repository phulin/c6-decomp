#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeBuilding : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236a150
    static const char * GetTypeName();
    // XP2 declaration 0x236a160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434450
    virtual ~GrantFreeBuilding();
    // XP2 declaration 0x24e49c0
    GrantFreeBuilding();
private:
    GameCore::BuildingTypes m_Building;  // 0x8
    bool m_bIgnorePrereqs;  // 0xc
};

} // namespace xp2::GameEffects::Effects
