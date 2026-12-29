#pragma once
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_City.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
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
