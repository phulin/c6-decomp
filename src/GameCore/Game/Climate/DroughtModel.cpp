#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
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
#include "au/GameCore/Game/Climate/DroughtModel.cpp.h"

namespace GameCore::Game::Climate {























// Linux XP2 RVA 0x2c87dd0
uint DroughtModel::GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetDroughtPlots(kID, kPlots);
}

// Linux XP2 RVA 0x2cb74a0
uint DroughtModel::GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetDroughtPlots(kDrought, kPlots);
}



} // namespace GameCore::Game::Climate
