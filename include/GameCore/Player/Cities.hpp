#pragma once

#include <EASTL/vector.h>
#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class Cities {
public:
    // XP2 declaration 0x1fe2870
    // DWARF: RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator begin() const;
    xp2::Type<"RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator"> begin() const;
    // XP2 declaration 0x1fe2880
    // DWARF: RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator end() const;
    xp2::Type<"RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator"> end() const;
    // XP2 declaration 0x20a8cc0
    // DWARF: RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator begin();
    xp2::Type<"RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator"> begin();
    // XP2 declaration 0x20a8cd0
    // DWARF: RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator end();
    xp2::Type<"RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator"> end();
    // XP2 declaration 0x2a589c0
    ~Cities();
    // XP2 declaration 0x2a59720
    // DWARF: GameCore::City::Instance * Create(const GameCore::City::InitializationParameters & kParameters, int iX, int iY, const GameCore::City::Placement::Parameters * pkPlacement);
    GameCore::City::Instance * Create(const GameCore::City::InitializationParameters & kParameters, int iX, int iY, const xp2::Type<"GameCore::City::Placement::Parameters"> * pkPlacement);
    // XP2 declaration 0x2a59fd0
    unsigned int GetAICitiesCaptured(bool neverHuman) const;
private:
    ::c6::FAutoArchiveClassContainer<GameCore::Player::Cities> m_syncArchive{*this, "Player::Cities"};  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x98
    xp2::Type<"GameCore::Player::Cities::CityList"> m_kCities;  // 0xa0
    bool m_Initialized;  // 0xe8
    unsigned int m_uiPeakCities;  // 0xec
    bool m_bCitiesFreshWaterHousingBonus;  // 0xf0
    int m_iCityUrbanDefenses;  // 0xf4
    GameCore::Message::Handle m_kOnGameStateLocked;  // 0xf8
    ::c6::FAutoVariable<GameCore::ContinentTypes, GameCore::Player::Cities> m_eHomeContinent;  // 0x108
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::ContinentTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities>"> m_aeSettledContinents;  // 0x120
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities>"> m_buildingBuildMap;  // 0x148
    ::c6::FAutoVariable<eastl::vector<eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>>, GameCore::Player::Cities> m_buildingBuildOverrides;  // 0x170
    ::c6::FAutoVariable<int, GameCore::Player::Cities> m_iExtraStartingPopulationOffHomeContinent;  // 0x1a0
    ::c6::FAutoVariable<int, GameCore::Player::Cities> m_iPopulationAfterConquest;  // 0x1b8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities>"> m_bannedBuildings;  // 0x1d0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities>"> m_bannedDistricts;  // 0x1f8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities>"> m_bannedDistrictBuildings;  // 0x220
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities>"> m_bannedProjects;  // 0x248
};

} // namespace GameCore::Player
