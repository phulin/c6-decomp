#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/AllianceEffect.hpp"

namespace xp2::GameEffects::Effects {

class AllianceGrantSharedVis : public GameEffects::Effects::AllianceEffect {
public:
    // XP2 declaration 0x23aa050
    static const char * GetTypeName();
    // XP2 declaration 0x23aa060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24366b0
    // XP2 declaration 0x24366e0
    virtual ~AllianceGrantSharedVis();
    // XP2 declaration 0x2597910
    AllianceGrantSharedVis();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
};

} // namespace xp2::GameEffects::Effects
