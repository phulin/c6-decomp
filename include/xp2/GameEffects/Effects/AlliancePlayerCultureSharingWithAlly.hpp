#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/AllianceEffect.hpp"

namespace xp2::GameEffects::Effects {

class AlliancePlayerCultureSharingWithAlly : public GameEffects::Effects::AllianceEffect {
public:
    // XP2 declaration 0x23aa1d0
    static const char * GetTypeName();
    // XP2 declaration 0x23aa1e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436700
    // XP2 declaration 0x2436730
    virtual ~AlliancePlayerCultureSharingWithAlly();
    // XP2 declaration 0x2597e90
    AlliancePlayerCultureSharingWithAlly();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
};

} // namespace xp2::GameEffects::Effects
