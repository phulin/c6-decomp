#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlotYield : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2352ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2352ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24327a0
    // XP2 declaration 0x24327d0
    virtual ~AdjustPlotYield();
    // XP2 declaration 0x24a7110
    AdjustPlotYield();
private:
    xp2::Type<"std::__1::vector<int, std::__1::allocator<int> >"> m_Amounts;  // 0x8
    xp2::Type<"std::__1::vector<GameCore::YieldTypes, std::__1::allocator<GameCore::YieldTypes> >"> m_Yields;  // 0x20
};

} // namespace xp2::GameEffects::Effects
