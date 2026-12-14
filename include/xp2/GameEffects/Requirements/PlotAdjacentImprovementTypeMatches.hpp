#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentImprovementTypeMatches : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238b5a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238b830
    // XP2 declaration 0x238b900
    virtual ~PlotAdjacentImprovementTypeMatches();
private:
    GameCore::ImprovementTypes m_eImprovementType;  // 0xa4
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementConstructedEventHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementDestroyedEventHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementPillagedEventHandle;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementRepairedEventHandle;  // 0xd8
};

} // namespace xp2::GameEffects::Requirements
