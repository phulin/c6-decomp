#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddDiploYieldModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a1130
    static const char * GetTypeName();
    // XP2 declaration 0x23a1140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24357b0
    virtual ~AddDiploYieldModifier();
    // XP2 declaration 0x2572c10
    AddDiploYieldModifier();
private:
    GameCore::DiplomaticYieldSources m_eSource;  // 0x8
    GameCore::YieldTypes m_eYield;  // 0xc
    int m_iTurnsActive;  // 0x10
    int m_iYieldModifier;  // 0x14
    bool m_bStackWithOtherDiploYieldModifiers;  // 0x18
};

} // namespace xp2::GameEffects::Effects
