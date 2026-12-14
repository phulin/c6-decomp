#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class ChangeUnitOperationAvailable : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d97e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d97f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438830
    virtual ~ChangeUnitOperationAvailable();
    // XP2 declaration 0x2617ef0
    ChangeUnitOperationAvailable();
private:
    GameCore::UnitOperationTypes m_eOperationType;  // 0x8
    bool m_bAvailable;  // 0xc
};

} // namespace xp2::GameEffects::Effects
