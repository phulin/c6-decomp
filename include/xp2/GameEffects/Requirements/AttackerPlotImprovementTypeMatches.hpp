#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AttackerPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class AttackerPlotImprovementTypeMatches : public GameEffects::Requirements::AttackerPlotRequirement {
public:
    // XP2 declaration 0x2374650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23747f0
    // XP2 declaration 0x2374870
    virtual ~AttackerPlotImprovementTypeMatches();
private:
    GameCore::ImprovementTypes m_eImprovementType;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementConstructedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementDestroyedEventHandle;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
