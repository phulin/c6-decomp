#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BeliefEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustReligionEnableAutoSpread : public GameEffects::Effects::BeliefEffect {
public:
    // XP2 declaration 0x2353880
    static const char * GetTypeName();
    // XP2 declaration 0x2353890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24328c0
    virtual ~AdjustReligionEnableAutoSpread();
    // XP2 declaration 0x24a9440
    AdjustReligionEnableAutoSpread();
private:
    int m_Enable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
