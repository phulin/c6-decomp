#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotImprovedResourceClassTypeMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x2641530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2641a90
    // XP2 declaration 0x2641bc0
    virtual ~PlotImprovedResourceClassTypeMatches();
private:
    xp2::Type<"std::__1::string"> m_ResourceClassType;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ResourceHarvestedHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_TileResourceVisibilityChangedEventHandle;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementConstructedEventHandle;  // 0xd8
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementDestroyedEventHandle;  // 0xe8
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementPillagedEventHandle;  // 0xf8
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementRepairedEventHandle;  // 0x108
};

} // namespace xp2::GameEffects::Requirements
