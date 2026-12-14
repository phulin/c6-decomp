#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeUnitByClass : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236aff0
    static const char * GetTypeName();
    // XP2 declaration 0x236b000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434550
    virtual ~GrantFreeUnitByClass();
    // XP2 declaration 0x24e75b0
    GrantFreeUnitByClass();
private:
    GameCore::UnitPromotionClassTypes m_eClass;  // 0x8
};

} // namespace xp2::GameEffects::Effects
