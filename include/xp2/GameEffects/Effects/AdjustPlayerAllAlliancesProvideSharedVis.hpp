#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAllAlliancesProvideSharedVis : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a59a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a59b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435f70
    virtual ~AdjustPlayerAllAlliancesProvideSharedVis();
    // XP2 declaration 0x2585ab0
    AdjustPlayerAllAlliancesProvideSharedVis();
private:
    bool m_bNoPenalties;  // 0x8
};

} // namespace xp2::GameEffects::Effects
