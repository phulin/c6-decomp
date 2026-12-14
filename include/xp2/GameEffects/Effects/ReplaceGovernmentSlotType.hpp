#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class ReplaceGovernmentSlotType : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23aeda0
    static const char * GetTypeName();
    // XP2 declaration 0x23aedb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436e30
    virtual ~ReplaceGovernmentSlotType();
    // XP2 declaration 0x25a2a30
    ReplaceGovernmentSlotType();
private:
    GameCore::GovernmentSlotTypes m_eReplacedGovernmentSlotType;  // 0x8
    GameCore::GovernmentSlotTypes m_eAddedGovernmentSlotType;  // 0xc
    bool m_bReplacesAll;  // 0x10
};

} // namespace xp2::GameEffects::Effects
