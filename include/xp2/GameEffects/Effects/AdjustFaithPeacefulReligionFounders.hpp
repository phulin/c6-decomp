#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFaithPeacefulReligionFounders : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234bf70
    static const char * GetTypeName();
    // XP2 declaration 0x234bf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431bf0
    virtual ~AdjustFaithPeacefulReligionFounders();
    // XP2 declaration 0x2488f80
    AdjustFaithPeacefulReligionFounders();
private:
    int m_amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
