#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Exports/City.hpp"
#include "GameCore/Interfaces/ICore.hpp"
#include "GameCore/Map/Plot/CityAttributes.inl"
#include "GameCore/City/CManager.hpp"
#include "au/GameCore/City/CManager.cpp.h"

namespace GameCore::City {

static GameCore::Map::Plot::CityAttributes ms_empty;

// Linux XP2 RVA 0x286dc00
const GameCore::City::Instance * CManager::GetCity(const GameCore::Player::ComponentID & kCityID) {
    return kCityID.IsValid() ? GetCity(kCityID.GetOwner(), kCityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dc40
const GameCore::City::Instance * CManager::GetCity(GameCore::PlayerTypes ePlayer, uint uiCityID) {
    const auto* player = Player::Manager::Get().GetValidPlayer(ePlayer);
    return player ? player->GetCities().Find(uiCityID) : nullptr;
}

// Linux XP2 RVA 0x286dc80
const GameCore::City::Instance * CManager::GetCityAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto cityID = Map::Get().GetCities().GetCity(kLocation);
    return cityID.IsValid() ? GetCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dd00
const GameCore::City::Instance * CManager::GetCityAt(uint uiPlotIndex) {
    const auto cityID = Map::Get().GetCities().GetCity(uiPlotIndex);
    return cityID.IsValid() ? GetCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dd70
GameCore::City::IInstancePtr CManager::GetCity(const GameCore::Interfaces::ICore & kParent,
                                                const GameCore::Player::ComponentID & kCityID) {
    if (!kCityID.IsValid()) return nullptr;

    GameCore::City::Instance * city = nullptr;
    if (kParent.IsFinalKindOf(0)) {
        const auto* player = Player::Manager::Get().GetValidPlayer(kCityID.GetOwner());
        if (player) city = player->GetCities().Find(kCityID.GetID());
        return city ? GameCore::City::IInstancePtr(new GameCore::Exports::City(city))
                    : GameCore::City::IInstancePtr();
    }

    const auto* player = GameCore::Cache::Player::Manager::GetInstance().GetValidPlayer(kCityID.GetOwner());
    const auto* cachedCity = player ? player->GetCities().Find(kCityID.GetID()) : nullptr;
    return cachedCity ? GameCore::City::IInstancePtr(new GameCore::Exports::City(cachedCity))
                      : GameCore::City::IInstancePtr();
}

// Linux XP2 RVA 0x286de80
GameCore::City::IInstancePtr CManager::GetCityAt(const GameCore::Interfaces::ICore & kParent,
                                                  const GameCore::PlotCoord & kLocation) {
    const auto cityID = Map::GetInstance(kParent).GetCities().GetCity(kLocation);
    return GetCity(kParent, cityID);
}

// Linux XP2 RVA 0x286dee0
GameCore::City::IInstancePtr CManager::GetCityAt(const GameCore::Interfaces::ICore & kParent,
                                                  uint uiPlotIndex) {
    const auto cityID = Map::GetInstance(kParent).GetCities().GetCity(uiPlotIndex);
    return GetCity(kParent, cityID);
}

// Linux XP2 RVA 0x286df40
GameCore::City::Instance * CManager::EditCity(GameCore::PlayerTypes ePlayer, uint uiCityID) {
    auto* player = Player::Manager::Edit().EditValidPlayer(ePlayer);
    return player ? player->EditCities().Find(uiCityID) : nullptr;
}

// Linux XP2 RVA 0x286df80
GameCore::City::Instance * CManager::EditCity(const GameCore::Player::ComponentID & kCityID) {
    if (!kCityID.IsValid()) return nullptr;
    return EditCity(kCityID.GetOwner(), kCityID.GetID());
}

// Linux XP2 RVA 0x286dfc0
GameCore::City::Instance * CManager::EditCityAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto cityID = Map::Get().GetCities().GetCity(kLocation);
    return cityID.IsValid() ? EditCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e040
GameCore::City::Instance * CManager::EditCityAt(uint uiPlotIndex) {
    const auto cityID = Map::Get().GetCities().GetCity(uiPlotIndex);
    return cityID.IsValid() ? EditCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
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

// Linux XP2 RVA 0x286e150
const GameCore::District::Instance * CManager::GetDistrictAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto districtID = Map::Get().GetCities().GetDistrict(kLocation);
    return districtID.IsValid() ? GetDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e1d0
const GameCore::District::Instance * CManager::GetDistrictAt(uint uiPlotIndex) {
    const auto districtID = Map::Get().GetCities().GetDistrict(uiPlotIndex);
    return districtID.IsValid() ? GetDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e240
GameCore::District::Instance * CManager::EditDistrict(const GameCore::Player::ComponentID & kDistrictID) {
    if (!kDistrictID.IsValid()) return nullptr;
    return EditDistrict(kDistrictID.GetOwner(), kDistrictID.GetID());
}

// Linux XP2 RVA 0x286e280
GameCore::District::Instance * CManager::EditDistrict(GameCore::PlayerTypes ePlayer, uint uiDistrictID) {
    auto* player = Player::Manager::Edit().EditValidPlayer(ePlayer);
    return player ? player->EditDistricts().Find(uiDistrictID) : nullptr;
}

// Linux XP2 RVA 0x286e2c0
GameCore::District::Instance * CManager::EditDistrictAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto districtID = Map::Get().GetCities().GetDistrict(kLocation);
    return districtID.IsValid() ? EditDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e340
GameCore::District::Instance * CManager::EditDistrictAt(uint uiPlotIndex) {
    const auto districtID = Map::Get().GetCities().GetDistrict(uiPlotIndex);
    return districtID.IsValid() ? EditDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e3b0
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(const GameCore::Map::Plot::Instance * pkPlot) {
    return pkPlot ? pkPlot->GetCityAttributes() : ms_empty;
}

// Linux XP2 RVA 0x286e3d0
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(int iPlotIndex) {
    const auto* plot = Map::Get().GetPlot(iPlotIndex);
    if (plot) return plot->GetCityAttributes();
    return ms_empty;
}

// Linux XP2 RVA 0x286e710
GameCore::PlotCoord CManager::GetLocation(const GameCore::City::Instance * pkInstance) {
    if (pkInstance) return pkInstance->GetLocation();
    return GameCore::PlotCoord();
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

// Linux XP2 RVA 0x286e4d0
const char * CManager::GetTypeName(const GameCore::District::Instance * pkDistrict) {
    if (pkDistrict) {
        const auto* district = Definitions::GetDistrictDefinitions().At(
            static_cast<uint>(pkDistrict->GetType()));
        if (district) return district->GetName();
    }
    return "Unknown District Type";
}

// Linux XP2 RVA 0x286e590
const char * CManager::GetOwnerCivilizationAdjective(const GameCore::District::Instance * pkDistrict) {
    if (pkDistrict) {
        const auto owner = pkDistrict->GetOwner();
        if (owner == GameCore::PlayerTypes(-1)) return "Unknown Owner";
        const auto* player = Player::Manager::Get().GetValidPlayer(owner);
        return player ? player->GetCivilizationAdjective() : "Unknown Owner";
    }
    return "Unknown Owner";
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

namespace GameCore::City {

} // namespace GameCore::City

namespace GameCore::City {

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x286e650
const char * CManager::GetName(const GameCore::Player::ComponentID & kID) {
    if (kID.GetType() == static_cast<GameCore::Player::ComponentID::Type>(2)) return GetName(GetCity(kID));
    return "Unknown City";
}

// Linux XP2 RVA 0x286e620
const char * CManager::GetName(const GameCore::City::Instance * pkCity) {
    if (pkCity) {
        if (pkCity->GetName()) return pkCity->GetName();
        return "Unknown City";
    }
    return "Unknown City";
}

} // namespace GameCore::City
