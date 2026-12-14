#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdoptAllyFoundedReligions : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x235ced0
    static const char * GetTypeName();
    // XP2 declaration 0x235cee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433940
    virtual ~AdoptAllyFoundedReligions();
    // XP2 declaration 0x24cebe0
    AdoptAllyFoundedReligions();
private:
    bool m_bAdopt;  // 0x8
};

} // namespace xp2::GameEffects::Effects
