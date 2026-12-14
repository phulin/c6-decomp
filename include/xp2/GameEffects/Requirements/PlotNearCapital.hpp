#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotNearCapital : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238e890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238e930
    // XP2 declaration 0x238e990
    virtual ~PlotNearCapital();
private:
    int m_iMinDistance;  // 0xa0
    int m_iMaxDistance;  // 0xa4
    xp2::Type<"GameCore::Message::Handle"> m_PlayerCapitalChanged;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
