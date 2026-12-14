#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotDistrictTagMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c60a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c6480
    // XP2 declaration 0x23c6560
    virtual ~PlotDistrictTagMatches();
private:
    xp2::Type<"std::__1::string"> m_Tag;  // 0xa0
    bool m_bMustBeFunctioning;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_DistrictBuiltEventHandle;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_DistrictDestroyedEventHandle;  // 0xd0
    xp2::Type<"GameCore::Message::Handle"> m_DistrictPillagedEventHandle;  // 0xe0
    xp2::Type<"GameCore::Message::Handle"> m_DistrictRepairedEventHandle;  // 0xf0
};

} // namespace xp2::GameEffects::Requirements
