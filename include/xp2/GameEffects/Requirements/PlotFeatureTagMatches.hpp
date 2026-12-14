#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotFeatureTagMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238ce70
    // XP2 declaration 0x238cf00
    virtual ~PlotFeatureTagMatches();
private:
    xp2::Type<"GameCore::Message::Handle"> m_FeaturePlacedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_FeatureRemovedEventHandle;  // 0xb0
    xp2::Type<"std::__1::string"> m_Tag;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
