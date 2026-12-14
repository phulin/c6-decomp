#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentToOwner : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x238bde0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238c130
    // XP2 declaration 0x238c1b0
    virtual ~PlotAdjacentToOwner();
private:
    int m_MinDistance;  // 0x88
    int m_MaxDistance;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnContextMovedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnSubjectMovedEventHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
