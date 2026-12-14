#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerOwnedLuxuryAmenities : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f8c0
    static const char * GetTypeName();
    // XP2 declaration 0x234f8d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432290
    virtual ~AdjustPlayerOwnedLuxuryAmenities();
    // XP2 declaration 0x249a320
    AdjustPlayerOwnedLuxuryAmenities();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
