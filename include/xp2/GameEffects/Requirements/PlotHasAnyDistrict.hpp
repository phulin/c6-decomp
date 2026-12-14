#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotHasAnyDistrict : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c6c50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c6f10
    // XP2 declaration 0x23c6fe0
    virtual ~PlotHasAnyDistrict();
private:
    bool m_bMustBeFunctioning;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_DistrictConstructedEventHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_DistrictDestroyedEventHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_DistrictPillagedEventHandle;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_DistrictRepairedEventHandle;  // 0xd8
};

} // namespace xp2::GameEffects::Requirements
