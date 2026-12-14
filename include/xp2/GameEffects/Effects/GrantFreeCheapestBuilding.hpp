#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeCheapestBuilding : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236a420
    static const char * GetTypeName();
    // XP2 declaration 0x236a430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434490
    virtual ~GrantFreeCheapestBuilding();
    // XP2 declaration 0x24e5480
    GrantFreeCheapestBuilding();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
