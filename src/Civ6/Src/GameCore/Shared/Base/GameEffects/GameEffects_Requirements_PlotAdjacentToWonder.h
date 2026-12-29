#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AdjacentPlotRequirement.h"

namespace GameEffects::Requirements {

class PlotAdjacentToWonder final : public GameEffects::Requirements::AdjacentPlotRequirement {
protected:
    GameCore::Message::Handle m_OnBuildingConstructedHandle;
    GameCore::Message::Handle m_OnBuildingDestroyedHandle;
    GameCore::Message::Handle m_OnBuildingPillagedHandle;
public:
    // XP2 declaration 0x238c540
    // XP2 declaration 0x238c5f0
    virtual ~PlotAdjacentToWonder();
    // XP2 declaration 0x238c350
    static const char * GetTypeName();
    // XP2 declaration 0x238c360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x238c370
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238c610
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
    // XP2 declaration 0x238c680
    void OnBuildingConstructed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x238c700
    void OnBuildingDestroyed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x238c780
    void OnBuildingPillageChanged(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
};

} // namespace GameEffects::Requirements
