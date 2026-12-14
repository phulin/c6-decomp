#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AttackerPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class AttackerPlotImprovementDefenseStrength : public GameEffects::Requirements::AttackerPlotRequirement {
public:
    // XP2 declaration 0x2374150
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2374420
    // XP2 declaration 0x2374550
    virtual ~AttackerPlotImprovementDefenseStrength();
private:
    int m_iAmount;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementConstructedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementDestroyedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementPillagedEventHandle;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementRepairedEventHandle;  // 0xd0
};

} // namespace xp2::GameEffects::Requirements
