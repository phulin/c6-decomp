#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotAdjacentBuildingTypeMatches final : public GameEffects::Requirements::AdjacentPlotRequirement {
    GameCore::BuildingTypes m_eBuildingType;
    GameCore::Message::Handle m_BuildingConstructedEventHandle;
    GameCore::Message::Handle m_BuildingDestroyedEventHandle;
    GameCore::Message::Handle m_BuildingPillagedEventHandle;
public:
    // XP2 declaration 0x238a0d0
    // XP2 declaration 0x238a180
    virtual ~PlotAdjacentBuildingTypeMatches();
    // XP2 declaration 0x2389e60
    static const char * GetTypeName();
    // XP2 declaration 0x2389e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2389ec0
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238a1a0
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
    // XP2 declaration 0x238a250
    void OnBuildingChanged(GameCore::BuildingTypes eBuilding);
};

} // namespace GameEffects::Requirements
