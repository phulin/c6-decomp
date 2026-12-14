#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitsReligiousStrengthByRelionType : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d8740
    static const char * GetTypeName();
    // XP2 declaration 0x23d8750
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24386c0
    virtual ~AdjustUnitsReligiousStrengthByRelionType();
    // XP2 declaration 0x2615900
    AdjustUnitsReligiousStrengthByRelionType();
private:
    GameCore::ReligionTypes m_eReligion;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
