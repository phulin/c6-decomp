#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotAdjacentFeatureTypeMatches final : public GameEffects::Requirements::AdjacentPlotRequirement {
    GameCore::FeatureTypes m_eFeatureType;
    bool m_CanBeAdded;
    GameCore::Message::Handle m_FeaturePlacedEventHandle;
    GameCore::Message::Handle m_FeatureRemovedEventHandle;
public:
    // XP2 declaration 0x238a440
    // XP2 declaration 0x238a4c0
    virtual ~PlotAdjacentFeatureTypeMatches();
    // XP2 declaration 0x238a270
    static const char * GetTypeName();
    // XP2 declaration 0x238a280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238a290
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238a4e0
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
    // XP2 declaration 0x238a510
    void OnFeaturePlacedOrRemoved(GameCore::FeatureTypes eFeature);
};

} // namespace GameEffects::Requirements
