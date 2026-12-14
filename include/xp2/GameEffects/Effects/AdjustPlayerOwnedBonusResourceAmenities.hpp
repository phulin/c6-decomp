#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerOwnedBonusResourceAmenities : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f7e0
    static const char * GetTypeName();
    // XP2 declaration 0x234f7f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432270
    virtual ~AdjustPlayerOwnedBonusResourceAmenities();
    // XP2 declaration 0x2499dc0
    AdjustPlayerOwnedBonusResourceAmenities();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
