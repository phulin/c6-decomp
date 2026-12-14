#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentFeatureTypeMatches : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238a280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238a440
    // XP2 declaration 0x238a4c0
    virtual ~PlotAdjacentFeatureTypeMatches();
private:
    GameCore::FeatureTypes m_eFeatureType;  // 0xa4
    bool m_CanBeAdded;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_FeaturePlacedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_FeatureRemovedEventHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
