#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityReligionOnCapture : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2347a60
    static const char * GetTypeName();
    // XP2 declaration 0x2347a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431480
    virtual ~AdjustCityReligionOnCapture();
    // XP2 declaration 0x2478490
    AdjustCityReligionOnCapture();
private:
    int m_bReligionCapture;  // 0x8
};

} // namespace xp2::GameEffects::Effects
