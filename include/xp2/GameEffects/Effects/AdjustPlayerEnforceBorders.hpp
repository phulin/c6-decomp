#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEnforceBorders : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e5b0
    static const char * GetTypeName();
    // XP2 declaration 0x234e5c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432040
    virtual ~AdjustPlayerEnforceBorders();
    // XP2 declaration 0x24946e0
    AdjustPlayerEnforceBorders();
private:
    bool m_bEnable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
