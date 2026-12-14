#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Districts {
public:
    // XP2 declaration 0x20a11b0
    // DWARF: RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator begin() const;
    xp2::Type<"RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator"> begin() const;
    // XP2 declaration 0x20a11c0
    // DWARF: RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator end() const;
    xp2::Type<"RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator"> end() const;
    // XP2 declaration 0x2ae08f0
    ~Districts();
    // XP2 declaration 0x2ae1960
    int GetDistrictCreationYield(GameCore::YieldTypes & eYield, GameCore::DistrictTypes eDistrict, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2ae21f0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2ae22b0
    GameCore::CivicTypes FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae23c0
    GameCore::TechTypes FindDistrictUnlockModifiedTech(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae2460
    GameCore::IDType FindCityConstructing(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2c8f590
    // DWARF: RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator Begin();
    xp2::Type<"RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator"> Begin();
    // XP2 declaration 0x2c8f5d0
    // DWARF: RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator End();
    xp2::Type<"RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator"> End();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Districts>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x98
    xp2::Type<"GameCore::Player::Districts::DistrictList"> m_kDistricts;  // 0xa0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Districts>"> m_iFreeBuildingWhenSpecialtyDistrictConstructed;  // 0xe8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Districts>"> m_iEnvoysNonSpecialty;  // 0x100
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts>"> m_aCurrentDistrictCost;  // 0x118
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts>"> m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept;  // 0x140
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts>"> m_aSpecificDistrictGrantEnvoys;  // 0x168
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts>"> m_aDistrictCannotBeBuiltAdjacentToCity;  // 0x190
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts>"> m_aFeatureRequiredForSpecialtyDistricts;  // 0x1b8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts>"> m_districtBuildMap;  // 0x1e0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>, GameCore::Player::Districts>"> m_aCreationYields;  // 0x208
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateUnit, eastl::allocator>, GameCore::Player::Districts>"> m_aCreationUnits;  // 0x238
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass, eastl::allocator>, GameCore::Player::Districts>"> m_aDistrictAndBuildingsCreationUnits;  // 0x268
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>, GameCore::Player::Districts>"> m_aUnlockTechs;  // 0x298
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>, GameCore::Player::Districts>"> m_aUnlockCivics;  // 0x2c8
};

} // namespace xp2::GameCore::Player
