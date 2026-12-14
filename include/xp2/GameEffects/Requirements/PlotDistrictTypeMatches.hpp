#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotDistrictTypeMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c6690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c6a60
    // XP2 declaration 0x23c6b30
    virtual ~PlotDistrictTypeMatches();
private:
    GameCore::DistrictTypes m_eDistrictType;  // 0xa0
    bool m_bExactMatch;  // 0xa4
    bool m_bMustBeFunctioning;  // 0xa5
    xp2::Type<"GameCore::Message::Handle"> m_DistrictBuiltEventHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_DistrictDestroyedEventHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_DistrictPillagedEventHandle;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_DistrictRepairedEventHandle;  // 0xd8
};

} // namespace xp2::GameEffects::Requirements
