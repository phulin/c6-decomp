#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentFriendlyUnitTagMatches : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x238a540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238a860
    // XP2 declaration 0x238a8d0
    virtual ~PlotAdjacentFriendlyUnitTagMatches();
private:
    xp2::Type<"std::__1::vector<bool, std::__1::allocator<bool> >"> m_ValidUnitTypes;  // 0x88
    bool m_bIncludeCenter;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
