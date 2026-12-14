#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/AllianceEffect.hpp"

namespace xp2::GameEffects::Effects {

class AlliancePlayerResearchAgreement : public GameEffects::Effects::AllianceEffect {
public:
    // XP2 declaration 0x23aa620
    static const char * GetTypeName();
    // XP2 declaration 0x23aa630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24367f0
    // XP2 declaration 0x2436820
    virtual ~AlliancePlayerResearchAgreement();
    // XP2 declaration 0x2598eb0
    AlliancePlayerResearchAgreement();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
};

} // namespace xp2::GameEffects::Effects
