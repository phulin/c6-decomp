#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Resources {
public:
    class ConvertResourceResults;
    // XP2 declaration 0x2b6c440
    ~Resources();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Resources>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources>"> m_aFreeResourceVisibility;  // 0x98
    xp2::Type<"FAutoVariable<int, GameCore::Player::Resources>"> m_iExtraAmenitiesPerOwnedLuxuryResource;  // 0xc0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Resources>"> m_iExtraAmenitiesPerOwnedBonusResource;  // 0xd8
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Resources>"> m_bFullAccessOneStrategic;  // 0xf0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Resources>"> m_iPreventHarvestResource;  // 0x108
    xp2::Type<"FAutoVariable<Types::Vector<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources>"> m_aResourceOwnership;  // 0x120
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>"> m_aAccumulatedResourcePerTurn;  // 0x148
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>"> m_aUnitResourceDemandPerTurn;  // 0x178
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>"> m_aPowerResourceDemandPerTurn;  // 0x1a8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources>"> m_aLuxuryAllocations;  // 0x1d8
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources>"> m_aiReservedResources;  // 0x200
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources>"> m_aiBannedResources;  // 0x228
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources>"> m_aiNoCapResources;  // 0x250
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>"> m_iExportResourceExtracted;  // 0x278
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>"> m_iImportResourceExtracted;  // 0x2a8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>"> m_iFreeResourcesExtracted;  // 0x2d8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>"> m_aiExtraAccumulationModifier;  // 0x308
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>"> m_aiResourceStockpileCapModifier;  // 0x338
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x368
};

class Resources::ConvertResourceResults {
public:
    // XP2 declaration 0x2b74c30
    Resources::ConvertResourceResults & operator=(Resources::ConvertResourceResults &&);
private:
    int iNumResourcesConverted;  // 0x0
    GameCore::FixedPoint xTotalPowerGenerated;  // 0x4
    GameCore::FixedPoint xPowerRemainder;  // 0x8
};

} // namespace xp2::GameCore::Player
