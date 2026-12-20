#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x21d5d50
bool DroughtModel::IsDroughtRelatedImprovement(GameCore::RandomEventTypes event, GameCore::ImprovementTypes improvement) const {
    return ClimateData::IsDroughtRelatedImprovement(event, improvement);
}

// Linux XP2 RVA 0x2974f00
bool DroughtModel::HaveActiveDrought() const {
    return ClimateData::HaveActiveDrought();
}

// Linux XP2 RVA 0x2c87d80
int DroughtModel::GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumDroughts(eEvent, eSeverity);
}

// Linux XP2 RVA 0x2c87da0
int DroughtModel::GetNumDroughts() const {
    return ClimateData::GetNumDroughts();
}

// Linux XP2 RVA 0x2c87db0
int DroughtModel::GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumActiveDroughts(eEvent, eSeverity);
}

// Linux XP2 RVA 0x2c87dc0
int DroughtModel::GetNumActiveDroughts() const {
    return ClimateData::GetNumActiveDroughts();
}

// Linux XP2 RVA 0x2cb7490
const GameCore::Game::Climate::Drought * DroughtModel::GetActiveDroughtByIndex(int iDroughtIndex) const {
    return ClimateData::GetActiveDroughtByIndex(iDroughtIndex);
}

// Linux XP2 RVA 0x2974360
const GameCore::Game::Climate::Drought * DroughtModel::GetDroughtByID(const GameCore::DroughtID kID) const {
    return ClimateData::GetDroughtByID(kID);
}

// Linux XP2 RVA 0x21d5d40
GameCore::RandomEventTypes DroughtModel::GetActiveDroughtTypeAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveDroughtTypeAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2cb74b0
const GameCore::Game::Climate::Drought * DroughtModel::GetActiveDroughtAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveDroughtAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2cb74c0
GameCore::DroughtID DroughtModel::GetActiveDroughtIDAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveDroughtIDAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2c87dd0
uint DroughtModel::GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetDroughtPlots(kID, kPlots);
}

// Linux XP2 RVA 0x2cb74a0
uint DroughtModel::GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetDroughtPlots(kDrought, kPlots);
}

// Linux XP2 RVA 0x2974c20
int DroughtModel::GetPreviousDroughtDistanceFromPlot(int iPlotIndex) const {
    return ClimateData::GetPreviousDroughtDistanceFromPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2974c10
bool DroughtModel::IsDroughtRevealed(const GameCore::Game::Climate::Drought & kDrought, GameCore::PlayerTypes ePlayer) const {
    return ClimateData::IsDroughtRevealed(kDrought, ePlayer);
}

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730d10
DroughtModel::DroughtModel() = default;

} // namespace GameCore::Game::Climate
