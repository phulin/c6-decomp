#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotResourceTagMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238f690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435500
    // XP2 declaration 0x2435530
    virtual ~PlotResourceTagMatches();
    // XP2 declaration 0x254a590
    PlotResourceTagMatches();
private:
    xp2::Type<"std::__1::string"> m_Tag;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
