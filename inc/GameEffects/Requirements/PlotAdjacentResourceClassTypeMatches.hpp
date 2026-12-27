#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotAdjacentResourceClassTypeMatches final : public GameEffects::Requirements::AdjacentPlotRequirement {
    GameCore::Message::Handle m_ResourceChangedEventHandle;
    std::string m_ResourceClassType;
public:
    // XP2 declaration 0x238bb40
    // XP2 declaration 0x238bbb0
    virtual ~PlotAdjacentResourceClassTypeMatches();
    // XP2 declaration 0x238b980
    static const char * GetTypeName();
    // XP2 declaration 0x238b990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238b9a0
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238bbd0
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
    // XP2 declaration 0x238bc40
    void OnResourceHarvested(GameCore::ResourceTypes eResource);
};

} // namespace GameEffects::Requirements
