#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustEscapeBoost : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x234b5c0
    static const char * GetTypeName();
    // XP2 declaration 0x234b5d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ae0
    virtual ~AdjustEscapeBoost();
    // XP2 declaration 0x24879d0
    AdjustEscapeBoost();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
