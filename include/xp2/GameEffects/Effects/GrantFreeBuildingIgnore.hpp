#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeBuildingIgnore : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236a2d0
    static const char * GetTypeName();
    // XP2 declaration 0x236a2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434470
    virtual ~GrantFreeBuildingIgnore();
    // XP2 declaration 0x24e4f20
    GrantFreeBuildingIgnore();
private:
    GameCore::BuildingTypes m_Building;  // 0x8
};

} // namespace xp2::GameEffects::Effects
