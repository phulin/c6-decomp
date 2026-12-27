#pragma once
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Building_XP2.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BuildingPower.inl"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
namespace GameCore::Definition {
inline void Building_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Building_XP2::~Building_XP2() = default;
}
namespace GameCore::Definition {
inline int32 Building_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Building_XP2::GetTypeHash() const {
    return m_BuildingTypeHash;
}
}
namespace GameCore::Definition {
inline bool Building_XP2::IsBlocksCoastalFlooding() const {
    return m_BlocksCoastalFlooding;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsBlocksCoastalFlooding(bool blocksCoastalFlooding) {
    m_BlocksCoastalFlooding = blocksCoastalFlooding;
}
}
namespace GameCore::Definition {
inline bool Building_XP2::IsBridge() const {
    return m_Bridge;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsBridge(bool bridge) {
    m_Bridge = bridge;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetBuildingType(const char * buildingType) {
    if (buildingType) m_BuildingType = buildingType;
    else m_BuildingType.Empty();
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}
}
namespace GameCore::Definition {
inline bool Building_XP2::IsCanalWonder() const {
    return m_CanalWonder;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsCanalWonder(bool canalWonder) {
    m_CanalWonder = canalWonder;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetCostMultiplierPerSeaLevel(int32 costMultiplierPerSeaLevel) {
    m_CostMultiplierPerSeaLevel = costMultiplierPerSeaLevel;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetCostMultiplierPerTile(int32 costMultiplierPerTile) {
    m_CostMultiplierPerTile = costMultiplierPerTile;
}
}
namespace GameCore::Definition {
inline int32 Building_XP2::GetEntertainmentBonusWithPower() const {
    return m_EntertainmentBonusWithPower;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetEntertainmentBonusWithPower(int32 entertainmentBonusWithPower) {
    m_EntertainmentBonusWithPower = entertainmentBonusWithPower;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsNuclearReactor(bool nuclearReactor) {
    m_NuclearReactor = nuclearReactor;
}
}
namespace GameCore::Definition {
inline bool Building_XP2::IsPillage() const {
    return m_Pillage;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsPillage(bool pillage) {
    m_Pillage = pillage;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsPreventsDrought(bool preventsDrought) {
    m_PreventsDrought = preventsDrought;
}
}
namespace GameCore::Definition {
inline bool Building_XP2::IsPreventsFloods() const {
    return m_PreventsFloods;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsPreventsFloods(bool preventsFloods) {
    m_PreventsFloods = preventsFloods;
}
}
namespace GameCore::Definition {
inline int32 Building_XP2::GetRequiredPower() const {
    return m_RequiredPower;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetRequiredPower(int32 requiredPower) {
    m_RequiredPower = requiredPower;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetBuildingReference(const Building * buildingReference) {
    m_BuildingReference = buildingReference;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetResourceTypeConvertedToPowerReference(const Resource * resourceTypeConvertedToPowerReference) {
    m_ResourceTypeConvertedToPowerReference = resourceTypeConvertedToPowerReference;
}
}
