#pragma once

#include <EASTL/vector.h>
#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/ParentPtr.hpp"
#include "RecycledIDContainer.hpp"
#include "XP2/Types.hpp"
#include <vector>

namespace GameCore::Player {

class Cities {
public:
    using CityList = RecycledIDContainer<GameCore::City::Instance, 8, 16>;

    const CityList& GetList() const;
    CityList& EditList();
    CityList::const_iterator begin() const;
    CityList::const_iterator end() const;
    CityList::iterator begin();
    CityList::iterator end();
    ~Cities();
private:
    ::FAutoArchiveClassContainer<GameCore::Player::Cities> m_syncArchive{*this, "Player::Cities"};  // 0x0
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;  // 0x98
    CityList m_kCities;  // 0xa0
    bool m_Initialized;  // 0xe8
    unsigned int m_uiPeakCities;  // 0xec
    bool m_bCitiesFreshWaterHousingBonus;  // 0xf0
    int m_iCityUrbanDefenses;  // 0xf4
    GameCore::Message::Handle m_kOnGameStateLocked;  // 0xf8
    ::FAutoVariable<GameCore::ContinentTypes, GameCore::Player::Cities> m_eHomeContinent;  // 0x108
    FAutoVariable<std::vector<GameCore::ContinentTypes>, GameCore::Player::Cities> m_aeSettledContinents;  // 0x120
    FAutoVariable<std::vector<GameCore::BuildingTypes>, GameCore::Player::Cities> m_buildingBuildMap;  // 0x148
    ::FAutoVariable<eastl::vector<eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>>, GameCore::Player::Cities> m_buildingBuildOverrides;  // 0x170
    ::FAutoVariable<int, GameCore::Player::Cities> m_iExtraStartingPopulationOffHomeContinent;  // 0x1a0
    ::FAutoVariable<int, GameCore::Player::Cities> m_iPopulationAfterConquest;  // 0x1b8
    FAutoVariable<std::vector<GameCore::BuildingTypes>, GameCore::Player::Cities> m_bannedBuildings;  // 0x1d0
    FAutoVariable<std::vector<GameCore::DistrictTypes>, GameCore::Player::Cities> m_bannedDistricts;  // 0x1f8
    FAutoVariable<std::vector<GameCore::DistrictTypes>, GameCore::Player::Cities> m_bannedDistrictBuildings;  // 0x220
    FAutoVariable<std::vector<GameCore::ProjectTypes>, GameCore::Player::Cities> m_bannedProjects;  // 0x248
};

} // namespace GameCore::Player
