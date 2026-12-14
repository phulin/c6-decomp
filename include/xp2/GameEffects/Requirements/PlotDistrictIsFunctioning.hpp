#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotDistrictIsFunctioning : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c5ca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c5ed0
    // XP2 declaration 0x23c5fa0
    virtual ~PlotDistrictIsFunctioning();
private:
    xp2::Type<"GameCore::Message::Handle"> m_DistrictBuiltEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_DistrictDestroyedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_DistrictPillagedEventHandle;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_DistrictRepairedEventHandle;  // 0xd0
};

} // namespace xp2::GameEffects::Requirements
