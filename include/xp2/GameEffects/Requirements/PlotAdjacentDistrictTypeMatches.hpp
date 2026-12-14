#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentDistrictTypeMatches : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x23c4770
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c4910
    // XP2 declaration 0x23c4990
    virtual ~PlotAdjacentDistrictTypeMatches();
private:
    GameCore::DistrictTypes m_eDistrictType;  // 0xa4
    xp2::Type<"GameCore::Message::Handle"> m_DistrictBuiltEventHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_DistrictDestroyedEventHandle;  // 0xb8
};

} // namespace xp2::GameEffects::Requirements
