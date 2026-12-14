#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotImprovementTagMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238d9f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238dc30
    // XP2 declaration 0x238dcc0
    virtual ~PlotImprovementTagMatches();
private:
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementConstructedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementDestroyedEventHandle;  // 0xb0
    xp2::Type<"std::__1::string"> m_Tag;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
