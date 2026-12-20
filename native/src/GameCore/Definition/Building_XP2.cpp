#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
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

// Linux XP2 RVA 0x231b080
void Building_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b0b0
const char * Building_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

// Linux XP2 RVA 0x2227980
Building_XP2::Building_XP2() = default;

// Linux XP2 RVA 0x22796d0
// Linux XP2 RVA 0x2279700
Building_XP2::~Building_XP2() = default;

// Linux XP2 RVA 0x2287b70
int32 Building_XP2::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22279e0
void Building_XP2::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22b2920
void Building_XP2::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x20a3030
uint32 Building_XP2::GetTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x21d5410
bool Building_XP2::IsBlocksCoastalFlooding() const {
    return m_BlocksCoastalFlooding;
}

// Linux XP2 RVA 0x22279f0
void Building_XP2::SetIsBlocksCoastalFlooding(bool blocksCoastalFlooding) {
    m_BlocksCoastalFlooding = blocksCoastalFlooding;
}

// Linux XP2 RVA 0x28696c0
bool Building_XP2::IsBridge() const {
    return m_Bridge;
}

// Linux XP2 RVA 0x2227a00
void Building_XP2::SetIsBridge(bool bridge) {
    m_Bridge = bridge;
}

// Linux XP2 RVA 0x277ebc0
uint32 Building_XP2::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x21ee370
void Building_XP2::SetBuildingType(const char * buildingType) {
    if (buildingType) m_BuildingType = buildingType;
    else m_BuildingType.Empty();
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x2a3e3f0
bool Building_XP2::IsCanalWonder() const {
    return m_CanalWonder;
}

// Linux XP2 RVA 0x2227a10
void Building_XP2::SetIsCanalWonder(bool canalWonder) {
    m_CanalWonder = canalWonder;
}

// Linux XP2 RVA 0x285f830
int32 Building_XP2::GetCostMultiplierPerSeaLevel() const {
    return m_CostMultiplierPerSeaLevel;
}

// Linux XP2 RVA 0x2227a20
void Building_XP2::SetCostMultiplierPerSeaLevel(int32 costMultiplierPerSeaLevel) {
    m_CostMultiplierPerSeaLevel = costMultiplierPerSeaLevel;
}

// Linux XP2 RVA 0x285f820
int32 Building_XP2::GetCostMultiplierPerTile() const {
    return m_CostMultiplierPerTile;
}

// Linux XP2 RVA 0x2227a30
void Building_XP2::SetCostMultiplierPerTile(int32 costMultiplierPerTile) {
    m_CostMultiplierPerTile = costMultiplierPerTile;
}

// Linux XP2 RVA 0x288c740
int32 Building_XP2::GetEntertainmentBonusWithPower() const {
    return m_EntertainmentBonusWithPower;
}

// Linux XP2 RVA 0x2227a40
void Building_XP2::SetEntertainmentBonusWithPower(int32 entertainmentBonusWithPower) {
    m_EntertainmentBonusWithPower = entertainmentBonusWithPower;
}

// Linux XP2 RVA 0x242d240
bool Building_XP2::IsNuclearReactor() const {
    return m_NuclearReactor;
}

// Linux XP2 RVA 0x2227a50
void Building_XP2::SetIsNuclearReactor(bool nuclearReactor) {
    m_NuclearReactor = nuclearReactor;
}

// Linux XP2 RVA 0x28e1190
bool Building_XP2::IsPillage() const {
    return m_Pillage;
}

// Linux XP2 RVA 0x2227a60
void Building_XP2::SetIsPillage(bool pillage) {
    m_Pillage = pillage;
}

// Linux XP2 RVA 0x2227a70
void Building_XP2::SetIsPreventsDrought(bool preventsDrought) {
    m_PreventsDrought = preventsDrought;
}

// Linux XP2 RVA 0x2dea3d0
bool Building_XP2::IsPreventsFloods() const {
    return m_PreventsFloods;
}

// Linux XP2 RVA 0x2227a80
void Building_XP2::SetIsPreventsFloods(bool preventsFloods) {
    m_PreventsFloods = preventsFloods;
}

// Linux XP2 RVA 0x21d5400
int32 Building_XP2::GetRequiredPower() const {
    return m_RequiredPower;
}

// Linux XP2 RVA 0x2227a90
void Building_XP2::SetRequiredPower(int32 requiredPower) {
    m_RequiredPower = requiredPower;
}

// Linux XP2 RVA 0x21ee3b0
void Building_XP2::SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower) {
    if (resourceTypeConvertedToPower) m_ResourceTypeConvertedToPower = ::String::Basic(resourceTypeConvertedToPower);
    else m_ResourceTypeConvertedToPower.Clear();
}

// Linux XP2 RVA 0x2287b90
void Building_XP2::SetBuildingReference(const Building * buildingReference) {
    m_BuildingReference = buildingReference;
}

// Linux XP2 RVA 0x20a1270
const Resource * Building_XP2::GetResourceTypeConvertedToPowerReference() const {
    return m_ResourceTypeConvertedToPowerReference;
}

// Linux XP2 RVA 0x2287bc0
void Building_XP2::SetResourceTypeConvertedToPowerReference(const Resource * resourceTypeConvertedToPowerReference) {
    m_ResourceTypeConvertedToPowerReference = resourceTypeConvertedToPowerReference;
}

} // namespace GameCore::Definition
