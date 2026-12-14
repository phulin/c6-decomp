#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerFreeGreatPersonPoints : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e770
    static const char * GetTypeName();
    // XP2 declaration 0x234e780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432080
    virtual ~AdjustPlayerFreeGreatPersonPoints();
    // XP2 declaration 0x24951a0
    AdjustPlayerFreeGreatPersonPoints();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
