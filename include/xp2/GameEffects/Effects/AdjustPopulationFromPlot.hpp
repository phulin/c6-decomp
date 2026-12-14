#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPopulationFromPlot : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23534e0
    static const char * GetTypeName();
    // XP2 declaration 0x23534f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432830
    // XP2 declaration 0x2432860
    virtual ~AdjustPopulationFromPlot();
    // XP2 declaration 0x24a8420
    AdjustPopulationFromPlot();
private:
    int m_Amount;  // 0x8
    GameEffects::ModifierObjectReference m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
