#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitFaithOnImprovementPlunder : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23a9510
    static const char * GetTypeName();
    // XP2 declaration 0x23a9520
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436560
    virtual ~AdjustUnitFaithOnImprovementPlunder();
    // XP2 declaration 0x2595340
    AdjustUnitFaithOnImprovementPlunder();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
