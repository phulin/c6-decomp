#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotHasAnyFeature : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c7100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c7410
    // XP2 declaration 0x23c7490
    virtual ~PlotHasAnyFeature();
private:
    xp2::Type<"GameCore::Message::Handle"> m_FeaturePlacedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_FeatureRemovedHandle;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
