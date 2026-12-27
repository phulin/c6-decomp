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

class PlotFeatureTypeMatches final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_FeaturePlacedEventHandle;
    GameCore::Message::Handle m_FeatureRemovedEventHandle;
    GameCore::FeatureTypes m_eFeatureType;
    bool m_CanBeAdded;
public:
    // XP2 declaration 0x238d190
    // XP2 declaration 0x238d210
    virtual ~PlotFeatureTypeMatches();
    // XP2 declaration 0x238cf90
    static const char * GetTypeName();
    // XP2 declaration 0x238cfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238cfe0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238d230
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238d260
    void OnFeaturePlacedOrRemoved(GameCore::FeatureTypes feature);
};

} // namespace GameEffects::Requirements
