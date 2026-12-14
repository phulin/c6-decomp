#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantProductionInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236c620
    static const char * GetTypeName();
    // XP2 declaration 0x236c630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434770
    virtual ~GrantProductionInCity();
    // XP2 declaration 0x24ec770
    GrantProductionInCity();
private:
    int m_Amount;  // 0x8
    bool m_KeepOverflow;  // 0xc
};

} // namespace xp2::GameEffects::Effects
