#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAnyoneCondemnsFavor : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23cd9a0
    static const char * GetTypeName();
    // XP2 declaration 0x23cd9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437430
    virtual ~AdjustAnyoneCondemnsFavor();
    // XP2 declaration 0x25e5430
    AdjustAnyoneCondemnsFavor();
private:
    int m_iAmount;  // 0x8
    GameCore::ReligionTypes m_eReligion;  // 0xc
};

} // namespace xp2::GameEffects::Effects
