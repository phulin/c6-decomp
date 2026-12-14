#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBannedDiplomaticActions : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cde30
    static const char * GetTypeName();
    // XP2 declaration 0x23cde40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24374b0
    virtual ~AdjustBannedDiplomaticActions();
    // XP2 declaration 0x25e69b0
    AdjustBannedDiplomaticActions();
private:
    GameCore::AI::DiplomaticActions m_DiploAction;  // 0x8
    bool m_Banned;  // 0xc
};

} // namespace xp2::GameEffects::Effects
