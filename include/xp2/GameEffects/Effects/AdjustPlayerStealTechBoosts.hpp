#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerStealTechBoosts : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23501a0
    static const char * GetTypeName();
    // XP2 declaration 0x23501b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432370
    virtual ~AdjustPlayerStealTechBoosts();
    // XP2 declaration 0x249ca30
    AdjustPlayerStealTechBoosts();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
