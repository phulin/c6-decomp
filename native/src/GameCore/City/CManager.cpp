#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/City/CManager.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x286dc00
const GameCore::City::Instance * CManager::GetCity(const GameCore::Player::ComponentID & kCityID) {
    return kCityID.IsValid() ? GetCity(kCityID.GetOwner(), kCityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dc40
const GameCore::City::Instance * CManager::GetCity(GameCore::PlayerTypes ePlayer, uint uiCityID) {
    const auto* player = Player::Manager::Get().GetValidPlayer(ePlayer);
    return player ? player->GetCities().Find(uiCityID) : nullptr;
}

// Linux XP2 RVA 0x286e0b0
const GameCore::District::Instance * CManager::GetDistrict(const GameCore::Player::ComponentID & kDistrictID) {
    if (!kDistrictID.IsValid()) return nullptr;
    const auto* player = Player::Manager::Get().GetValidPlayer(kDistrictID.GetOwner());
    return player ? player->GetDistricts().Find(kDistrictID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e110
const GameCore::District::Instance * CManager::GetDistrict(GameCore::PlayerTypes ePlayer, uint uiDistrictID) {
    const auto* player = Player::Manager::Get().GetValidPlayer(ePlayer);
    return player ? player->GetDistricts().Find(uiDistrictID) : nullptr;
}

// Linux XP2 RVA 0x286e710
GameCore::PlotCoord CManager::GetLocation(const GameCore::City::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetLocation() : GameCore::PlotCoord();
}

// Linux XP2 RVA 0x286e740
GameCore::PlotCoord CManager::GetLocation(const GameCore::District::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetLocation() : GameCore::PlotCoord();
}

// Linux XP2 RVA 0x286e770
GameCore::Player::CityID CManager::GetComponentID(const GameCore::City::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::CityID();
}

// Linux XP2 RVA 0x286e790
GameCore::Player::DistrictID CManager::GetComponentID(const GameCore::District::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::DistrictID();
}

// Linux XP2 RVA 0x286e450
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(GameCore::Map::Plot::Instance * pkPlot) {
    return pkPlot->EditCityAttributes();
}

// Linux XP2 RVA 0x286e460
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(int iPlotIndex) {
    return Map::Edit().EditPlot(iPlotIndex)->EditCityAttributes();
}

// Linux XP2 RVA 0x286e400
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(int x, int y) {
    return GetAttributes(Map::Get().GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x286e430
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(const GameCore::PlotCoord & kLocation) {
    return GetAttributes(Map::Get().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x286e480
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(int x, int y) {
    return EditAttributes(Map::Get().GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x286e4b0
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(const GameCore::PlotCoord & kLocation) {
    return EditAttributes(Map::Get().GetPlotIndex(kLocation));
}

} // namespace GameCore::City
