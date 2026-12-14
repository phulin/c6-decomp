#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustSpyOperationTime : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23544c0
    static const char * GetTypeName();
    // XP2 declaration 0x23544d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432a00
    virtual ~AdjustSpyOperationTime();
    // XP2 declaration 0x24aca00
    AdjustSpyOperationTime();
private:
    GameCore::UnitOperationTypes m_eOperationType;  // 0x8
    int m_iReductionPercent;  // 0xc
};

} // namespace xp2::GameEffects::Effects
