#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerBanChop : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d2720
    static const char * GetTypeName();
    // XP2 declaration 0x23d2730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437c60
    virtual ~AdjustPlayerBanChop();
    // XP2 declaration 0x25faed0
    AdjustPlayerBanChop();
private:
    GameCore::FeatureTypes m_eFeature;  // 0x8
};

} // namespace xp2::GameEffects::Effects
