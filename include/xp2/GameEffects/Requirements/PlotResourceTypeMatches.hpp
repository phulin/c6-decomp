#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotResourceTypeMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238f810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238f820
    // XP2 declaration 0x238f890
    virtual ~PlotResourceTypeMatches();
private:
    xp2::Type<"Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1, 0> >"> m_Resources;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ResourceHarvestedHandle;  // 0xb8
};

} // namespace xp2::GameEffects::Requirements
