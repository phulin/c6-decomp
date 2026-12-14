#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAlliancePlayerStrengthModifier : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23a1a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435870
    // XP2 declaration 0x24358a0
    virtual ~AdjustAlliancePlayerStrengthModifier();
    // XP2 declaration 0x2574c30
    AdjustAlliancePlayerStrengthModifier();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
};

} // namespace xp2::GameEffects::Effects
