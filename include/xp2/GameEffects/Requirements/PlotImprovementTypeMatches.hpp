#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotImprovementTypeMatches : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x238ddd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238e1c0
    // XP2 declaration 0x238e2b0
    virtual ~PlotImprovementTypeMatches();
private:
    bool m_bFixedPlot;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_UnitMovedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementConstructedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementDestroyedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementPillagedEventHandle;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementRepairedEventHandle;  // 0xd0
    GameCore::ImprovementTypes m_eImprovementType;  // 0xe0
    GameCore::PlayerTypes m_ePlayer;  // 0xe4
};

} // namespace xp2::GameEffects::Requirements
