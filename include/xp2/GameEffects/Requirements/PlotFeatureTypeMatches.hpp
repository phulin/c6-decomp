#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotFeatureTypeMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238cfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238d190
    // XP2 declaration 0x238d210
    virtual ~PlotFeatureTypeMatches();
private:
    xp2::Type<"GameCore::Message::Handle"> m_FeaturePlacedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_FeatureRemovedEventHandle;  // 0xb0
    GameCore::FeatureTypes m_eFeatureType;  // 0xc0
    bool m_CanBeAdded;  // 0xc4
};

} // namespace xp2::GameEffects::Requirements
