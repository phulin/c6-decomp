#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotHasAnyFeature final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_FeaturePlacedHandle;
    GameCore::Message::Handle m_FeatureRemovedHandle;
public:
    // XP2 declaration 0x23c7410
    // XP2 declaration 0x23c7490
    virtual ~PlotHasAnyFeature();
    // XP2 declaration 0x23c70f0
    static const char * GetTypeName();
    // XP2 declaration 0x23c7100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c7110
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c74b0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c74e0
    void OnFeatureChanged(const GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes feature);
};

} // namespace GameEffects::Requirements
