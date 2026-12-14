#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantTourismPerExcessLuxuries : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236d700
    static const char * GetTypeName();
    // XP2 declaration 0x236d710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434900
    virtual ~GrantTourismPerExcessLuxuries();
    // XP2 declaration 0x24efa30
    GrantTourismPerExcessLuxuries();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
