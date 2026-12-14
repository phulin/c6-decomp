#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AlliancePlayersShareSuzerain : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23aabf0
    static const char * GetTypeName();
    // XP2 declaration 0x23aac00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436930
    // XP2 declaration 0x2436960
    virtual ~AlliancePlayersShareSuzerain();
    // XP2 declaration 0x259a430
    AlliancePlayersShareSuzerain();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
};

} // namespace xp2::GameEffects::Effects
