#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCondemnProhibited : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23cfa80
    static const char * GetTypeName();
    // XP2 declaration 0x23cfa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437810
    virtual ~AdjustCondemnProhibited();
    // XP2 declaration 0x25efaa0
    AdjustCondemnProhibited();
private:
    bool m_Prohibited;  // 0x8
    GameCore::ReligionTypes m_eReligion;  // 0xc
};

} // namespace xp2::GameEffects::Effects
