#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotResourceClassTypeMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238f250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238f520
    // XP2 declaration 0x238f590
    virtual ~PlotResourceClassTypeMatches();
private:
    xp2::Type<"std::__1::string"> m_ResourceClassType;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ResourceHarvestedHandle;  // 0xb8
};

} // namespace xp2::GameEffects::Requirements
