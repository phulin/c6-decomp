#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerOtherGovernmentIntolerance : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f670
    static const char * GetTypeName();
    // XP2 declaration 0x234f680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432250
    virtual ~AdjustPlayerOtherGovernmentIntolerance();
    // XP2 declaration 0x2499860
    AdjustPlayerOtherGovernmentIntolerance();
private:
    int m_iOtherGovernmentIntoleranceMod1;  // 0x8
    int m_iOtherGovernmentIntoleranceMod2;  // 0xc
};

} // namespace xp2::GameEffects::Effects
