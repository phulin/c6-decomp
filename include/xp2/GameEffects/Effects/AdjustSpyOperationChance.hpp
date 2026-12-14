#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustSpyOperationChance : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2354350
    static const char * GetTypeName();
    // XP2 declaration 0x2354360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24329e0
    virtual ~AdjustSpyOperationChance();
    // XP2 declaration 0x24ac4a0
    AdjustSpyOperationChance();
private:
    GameCore::UnitOperationTypes m_eOperationType;  // 0x8
    bool m_bOffensive;  // 0xc
    int m_iAmount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
