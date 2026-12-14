#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerReligiousTourismReduction : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234ff70
    static const char * GetTypeName();
    // XP2 declaration 0x234ff80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432330
    virtual ~AdjustPlayerReligiousTourismReduction();
    // XP2 declaration 0x249bf70
    AdjustPlayerReligiousTourismReduction();
private:
    int m_iModifier;  // 0x8
};

} // namespace xp2::GameEffects::Effects
