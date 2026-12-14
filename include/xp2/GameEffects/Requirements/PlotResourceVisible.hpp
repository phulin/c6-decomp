#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotResourceVisible : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238fbf0
    // XP2 declaration 0x238fc50
    virtual ~PlotResourceVisible();
    // XP2 declaration 0x238fc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    xp2::Type<"GameCore::Message::Handle"> m_TileResourceVisibilityChangedEventHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
