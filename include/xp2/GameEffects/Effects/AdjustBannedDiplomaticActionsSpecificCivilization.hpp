#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBannedDiplomaticActionsSpecificCivilization : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cdf70
    static const char * GetTypeName();
    // XP2 declaration 0x23cdf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24374d0
    virtual ~AdjustBannedDiplomaticActionsSpecificCivilization();
    // XP2 declaration 0x25e6f10
    AdjustBannedDiplomaticActionsSpecificCivilization();
private:
    GameCore::AI::DiplomaticActions m_DiploAction;  // 0x8
    GameCore::CivilizationTypes m_CivilizationType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
