#include "GameCore/DroughtID.hpp"
#include "GameCore/StormID.hpp"
#include "GameCore/Game/Climate/OneOffModel.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730d20
OneOffModel::OneOffModel() = default;

// Linux XP2 RVA 0x2cb74f0
const GameCore::Game::Climate::OneOff * OneOffModel::GetOneOffByID(const GameCore::OneOffID kID) const {
    return ClimateData::GetOneOffByID(kID);
}

// Linux XP2 RVA 0x2cb7520
uint OneOffModel::GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetOneOffPlots(kOneOff, kPlots);
}

} // namespace GameCore::Game::Climate
