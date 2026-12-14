#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class TreatHolySiteAsHolyCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23af740
    static const char * GetTypeName();
    // XP2 declaration 0x23af750
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436f20
    virtual ~TreatHolySiteAsHolyCity();
    // XP2 declaration 0x25a4080
    TreatHolySiteAsHolyCity();
private:
    bool m_bValue;  // 0x8
};

} // namespace xp2::GameEffects::Effects
