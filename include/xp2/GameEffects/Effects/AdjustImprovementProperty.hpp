#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustImprovementProperty : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x234d810
    static const char * GetTypeName();
    // XP2 declaration 0x234d820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ee0
    virtual ~AdjustImprovementProperty();
    // XP2 declaration 0x2490b80
    AdjustImprovementProperty();
private:
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
