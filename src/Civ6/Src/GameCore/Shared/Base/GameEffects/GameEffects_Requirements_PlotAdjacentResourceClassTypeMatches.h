#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AdjacentPlotRequirement.h"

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
