#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/AllianceEffect.hpp"

namespace xp2::GameEffects::Effects {

class AlliancePlayerTourismSharingWithAlly : public GameEffects::Effects::AllianceEffect {
public:
    // XP2 declaration 0x23aa910
    static const char * GetTypeName();
    // XP2 declaration 0x23aa920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436890
    // XP2 declaration 0x24368c0
    virtual ~AlliancePlayerTourismSharingWithAlly();
    // XP2 declaration 0x2599970
    AlliancePlayerTourismSharingWithAlly();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
};

} // namespace xp2::GameEffects::Effects
