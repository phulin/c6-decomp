#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/AllianceEffect.hpp"

namespace xp2::GameEffects::Effects {

class AlliancePlayerReligiousPressure : public GameEffects::Effects::AllianceEffect {
public:
    // XP2 declaration 0x23aa4b0
    static const char * GetTypeName();
    // XP2 declaration 0x23aa4c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24367a0
    // XP2 declaration 0x24367d0
    virtual ~AlliancePlayerReligiousPressure();
    // XP2 declaration 0x2598950
    AlliancePlayerReligiousPressure();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
};

} // namespace xp2::GameEffects::Effects
