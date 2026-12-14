#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFeaturePrereq : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234c170
    static const char * GetTypeName();
    // XP2 declaration 0x234c180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431c30
    virtual ~AdjustFeaturePrereq();
    // XP2 declaration 0x2489a40
    AdjustFeaturePrereq();
private:
    GameCore::CivicTypes m_eCivic;  // 0x8
    GameCore::FeatureTypes m_eFeature;  // 0xc
};

} // namespace xp2::GameEffects::Effects
