#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class UnitTransferCityAsGiftAndApplyModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2372100
    static const char * GetTypeName();
    // XP2 declaration 0x2372110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434e60
    // XP2 declaration 0x2434e90
    virtual ~UnitTransferCityAsGiftAndApplyModifier();
    // XP2 declaration 0x24fbfd0
    UnitTransferCityAsGiftAndApplyModifier();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierId m_ModifierId;  // 0x10
};

} // namespace xp2::GameEffects::Effects
