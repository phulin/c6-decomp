#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentResourceClassTypeMatches : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238b990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238bb40
    // XP2 declaration 0x238bbb0
    virtual ~PlotAdjacentResourceClassTypeMatches();
private:
    xp2::Type<"GameCore::Message::Handle"> m_ResourceChangedEventHandle;  // 0xa8
    xp2::Type<"std::__1::string"> m_ResourceClassType;  // 0xb8
};

} // namespace xp2::GameEffects::Requirements
