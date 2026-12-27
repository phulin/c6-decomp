#pragma once
#include "GameCore/Player/Cities.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Cities.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator Cities::begin() const {
    return m_kCities.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator Cities::end() const {
    return m_kCities.end();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator Cities::begin() {
    return m_kCities.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator Cities::end() {
    return m_kCities.end();
}
}
inline void GameCore::Player::Cities::SetCitiesFreshWaterHousingBonus(bool value) { this->m_bCitiesFreshWaterHousingBonus = value; }
inline bool GameCore::Player::Cities::HasCitiesFreshWaterHousingBonus() const { return m_bCitiesFreshWaterHousingBonus; }
inline int GameCore::Player::Cities::GetExtraStartingPopulationOffHomeContinent() const { return m_iExtraStartingPopulationOffHomeContinent.get(); }
inline GameCore::ContinentTypes GameCore::Player::Cities::GetHomeContinent() const { return m_eHomeContinent.get(); }
namespace GameCore::Player {
inline uint Cities::GetCount() const {
    return m_kCities.Size();
}
}
namespace GameCore::Player {
inline bool Cities::HasEverBuiltACity() const {
    return m_uiPeakCities != 0;
}
}
namespace GameCore::Player {
inline void Cities::SetHomeContinent(ContinentTypes eNewValue) {
    m_eHomeContinent = eNewValue;
}
}
namespace GameCore::Player {
inline RecycledIDContainer<City::Instance, 8, 16>::const_iterator Cities::Begin() const {
    return m_kCities.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<City::Instance, 8, 16>::const_iterator Cities::End() const {
    return m_kCities.End();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<City::Instance, 8, 16>::iterator Cities::Begin() {
    return m_kCities.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<City::Instance, 8, 16>::iterator Cities::End() {
    return m_kCities.End();
}
}
namespace GameCore::Player {
inline BuildingTypes Cities::GetBuildBuilding(BuildingTypes eBuilding) const {
    const int index = static_cast<int>(eBuilding);
    return index < 0 ? BuildingTypes(-1) : m_buildingBuildMap.get()[index];
}
}
namespace GameCore::Player {
inline bool Cities::CanEverConstruct(BuildingTypes eBuilding) const {
    const int index = static_cast<int>(eBuilding);
    return index >= 0 && m_buildingBuildMap.get()[index] == eBuilding;
}
}
