#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/AllianceEffect.hpp"

namespace xp2::GameEffects::Effects {

class AlliancePlayerFaithIncomeFromAllyReligion : public GameEffects::Effects::AllianceEffect {
public:
    // XP2 declaration 0x23aaa80
    static const char * GetTypeName();
    // XP2 declaration 0x23aaa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24368e0
    // XP2 declaration 0x2436910
    virtual ~AlliancePlayerFaithIncomeFromAllyReligion();
    // XP2 declaration 0x2599ed0
    AlliancePlayerFaithIncomeFromAllyReligion();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
};

} // namespace xp2::GameEffects::Effects
