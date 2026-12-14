#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustImprovementGoodyHut : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234d620
    static const char * GetTypeName();
    // XP2 declaration 0x234d630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ea0
    virtual ~AdjustImprovementGoodyHut();
    // XP2 declaration 0x24900c0
    AdjustImprovementGoodyHut();
private:
    GameCore::ImprovementTypes m_Improvement;  // 0x8
    GameCore::ImprovementTypes m_GoodyHutImprovement;  // 0xc
};

} // namespace xp2::GameEffects::Effects
