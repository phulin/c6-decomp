#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAlliedWarWarmongerDiscount : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234dfc0
    static const char * GetTypeName();
    // XP2 declaration 0x234dfd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431f80
    virtual ~AdjustPlayerAlliedWarWarmongerDiscount();
    // XP2 declaration 0x24926a0
    AdjustPlayerAlliedWarWarmongerDiscount();
private:
    int m_Discount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
