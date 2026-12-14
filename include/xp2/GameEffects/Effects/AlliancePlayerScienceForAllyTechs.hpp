#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/AllianceEffect.hpp"

namespace xp2::GameEffects::Effects {

class AlliancePlayerScienceForAllyTechs : public GameEffects::Effects::AllianceEffect {
public:
    // XP2 declaration 0x23aa7a0
    static const char * GetTypeName();
    // XP2 declaration 0x23aa7b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436840
    // XP2 declaration 0x2436870
    virtual ~AlliancePlayerScienceForAllyTechs();
    // XP2 declaration 0x2599410
    AlliancePlayerScienceForAllyTechs();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
};

} // namespace xp2::GameEffects::Effects
