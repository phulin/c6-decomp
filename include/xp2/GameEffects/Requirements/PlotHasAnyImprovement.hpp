#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotHasAnyImprovement : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238d280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238d4e0
    // XP2 declaration 0x238d5b0
    virtual ~PlotHasAnyImprovement();
private:
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementConstructedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementDestroyedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementPillagedEventHandle;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementRepairedEventHandle;  // 0xd0
};

} // namespace xp2::GameEffects::Requirements
