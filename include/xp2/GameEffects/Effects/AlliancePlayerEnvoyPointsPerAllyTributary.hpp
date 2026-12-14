#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/AllianceEffect.hpp"

namespace xp2::GameEffects::Effects {

class AlliancePlayerEnvoyPointsPerAllyTributary : public GameEffects::Effects::AllianceEffect {
public:
    // XP2 declaration 0x23aa340
    static const char * GetTypeName();
    // XP2 declaration 0x23aa350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436750
    // XP2 declaration 0x2436780
    virtual ~AlliancePlayerEnvoyPointsPerAllyTributary();
    // XP2 declaration 0x25983f0
    AlliancePlayerEnvoyPointsPerAllyTributary();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
};

} // namespace xp2::GameEffects::Effects
