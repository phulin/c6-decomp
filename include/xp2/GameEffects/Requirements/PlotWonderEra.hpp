#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotWonderEra : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x2390840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2390b10
    // XP2 declaration 0x2390bc0
    virtual ~PlotWonderEra();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingDestroyedHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingPillagedHandle;  // 0xc0
    GameCore::EraTypes m_EraAtLeastIndex;  // 0xd0
    GameCore::EraTypes m_EraAtMostIndex;  // 0xd4
};

} // namespace xp2::GameEffects::Requirements
