#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
namespace GameCore::Definition {
inline void Building_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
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
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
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
