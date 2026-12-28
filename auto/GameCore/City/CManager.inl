#pragma once
#include "GameCore/City/CManager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Exports/City.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Player/DistrictID.hpp"
namespace GameCore::City {
inline GameCore::Player::CityID CManager::GetComponentID(const GameCore::City::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::CityID();
}
}
namespace GameCore::City {
inline GameCore::Player::DistrictID CManager::GetComponentID(const GameCore::District::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::DistrictID();
}
}
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Interfaces/ICore.hpp"
#include "GameCore/Map/Plot/CityAttributes.inl"
namespace GameCore::City {
inline GameCore::City::IInstancePtr CManager::GetCityAt(const GameCore::Interfaces::ICore & kParent,
                                                  const GameCore::PlotCoord & kLocation) {
    const auto cityID = Map::GetInstance(kParent).GetCities().GetCity(kLocation);
    return GetCity(kParent, cityID);
}
}
namespace GameCore::City {
inline GameCore::City::IInstancePtr CManager::GetCityAt(const GameCore::Interfaces::ICore & kParent,
                                                  uint uiPlotIndex) {
    const auto cityID = Map::GetInstance(kParent).GetCities().GetCity(uiPlotIndex);
    return GetCity(kParent, cityID);
}
}
namespace GameCore::City {
inline GameCore::District::Instance * CManager::EditDistrictAt(uint uiPlotIndex) {
    const auto districtID = Map::Get().GetCities().GetDistrict(uiPlotIndex);
    return districtID.IsValid() ? EditDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}
}
namespace GameCore::City {
inline GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(int iPlotIndex) {
    return Map::Edit().EditPlot(iPlotIndex)->EditCityAttributes();
}
}
namespace GameCore::City {
inline const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(int x, int y) {
    return GetAttributes(Map::Get().GetPlotIndex(x, y));
}
}
namespace GameCore::City {
inline GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(int x, int y) {
    return EditAttributes(Map::Get().GetPlotIndex(x, y));
}
}
