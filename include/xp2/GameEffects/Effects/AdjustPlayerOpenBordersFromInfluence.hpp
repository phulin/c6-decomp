#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerOpenBordersFromInfluence : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f5e0
    static const char * GetTypeName();
    // XP2 declaration 0x234f5f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432230
    virtual ~AdjustPlayerOpenBordersFromInfluence();
    // XP2 declaration 0x2499300
    AdjustPlayerOpenBordersFromInfluence();
private:
    GameCore::PlayerTypes m_OwnerID;  // 0x8
};

} // namespace xp2::GameEffects::Effects
