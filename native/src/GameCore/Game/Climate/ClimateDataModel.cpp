#include "GameCore/Game/Climate/NotificationData.hpp"
#include "FAutoVariableDestructor.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/DroughtID.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"
#include "GameCore/Game/Climate/ClimateDataModel.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730910
const GameCore::Game::Climate::ClimateData & ClimateDataModel::GetValues() const { return *this; }

// Linux XP2 RVA 0x2975250
ClimateDataModel::ClimateDataModel(FAutoArchive &) {}

// Linux XP2 RVA 0x243d5d0
int ClimateDataModel::GetClimateChangeLevel() const {
    return ClimateData::GetClimateChangeLevel();
}

// Linux XP2 RVA 0x2975300
int ClimateDataModel::GetClimateChangeFromRealism() const {
    return ClimateData::GetClimateChangeFromRealism();
}

// Linux XP2 RVA 0x2c87e20
int ClimateDataModel::GetClimateChangeFromTemperature() const {
    return ClimateData::GetClimateChangeFromTemperature();
}

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730d30
ClimateDataModel::ClimateDataModel() = default;

} // namespace GameCore::Game::Climate
