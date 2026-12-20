#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/RockBand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231de30
void Resource_Consumption::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x226c610
Resource_Consumption::Resource_Consumption() = default;

// Linux XP2 RVA 0x227fdd0
// Linux XP2 RVA 0x227fe00
Resource_Consumption::~Resource_Consumption() = default;

// Linux XP2 RVA 0x23204c0
int32 Resource_Consumption::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226c670
void Resource_Consumption::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22fdcf0
void Resource_Consumption::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x20e34b0
uint32 Resource_Consumption::GetTypeHash() const {
    return m_ResourceTypeHash;
}

// Linux XP2 RVA 0x231de60
const char * Resource_Consumption::GetTypeName() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x20e0290
bool Resource_Consumption::IsAccumulate() const {
    return m_Accumulate;
}

// Linux XP2 RVA 0x226c680
void Resource_Consumption::SetIsAccumulate(bool accumulate) {
    m_Accumulate = accumulate;
}

// Linux XP2 RVA 0x2b74a60
int32 Resource_Consumption::GetBaseExtractionRate() const {
    return m_BaseExtractionRate;
}

// Linux XP2 RVA 0x226c690
void Resource_Consumption::SetBaseExtractionRate(int32 baseExtractionRate) {
    m_BaseExtractionRate = baseExtractionRate;
}

// Linux XP2 RVA 0x2973ef0
int32 Resource_Consumption::GetCO2perkWh() const {
    return m_CO2perkWh;
}

// Linux XP2 RVA 0x226c6a0
void Resource_Consumption::SetCO2perkWh(int32 cO2perkWh) {
    m_CO2perkWh = cO2perkWh;
}

// Linux XP2 RVA 0x21d5f90
int32 Resource_Consumption::GetImprovedExtractionRate() const {
    return m_ImprovedExtractionRate;
}

// Linux XP2 RVA 0x226c6b0
void Resource_Consumption::SetImprovedExtractionRate(int32 improvedExtractionRate) {
    m_ImprovedExtractionRate = improvedExtractionRate;
}

// Linux XP2 RVA 0x2215a80
void Resource_Consumption::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = ::String::Basic(obsoleteTech);
    else m_ObsoleteTech.Clear();
}

// Linux XP2 RVA 0x20ded40
int32 Resource_Consumption::GetPowerProvided() const {
    return m_PowerProvided;
}

// Linux XP2 RVA 0x226c6c0
void Resource_Consumption::SetPowerProvided(int32 powerProvided) {
    m_PowerProvided = powerProvided;
}

// Linux XP2 RVA 0x20ded50
uint32 Resource_Consumption::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

// Linux XP2 RVA 0x2215ae0
void Resource_Consumption::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Empty();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x242c6d0
int32 Resource_Consumption::GetStockpileCap() const {
    return m_StockpileCap;
}

// Linux XP2 RVA 0x226c6d0
void Resource_Consumption::SetStockpileCap(int32 stockpileCap) {
    m_StockpileCap = stockpileCap;
}

// Linux XP2 RVA 0x21d6900
const Resource * Resource_Consumption::GetResourceReference() const {
    return m_ResourceReference;
}

// Linux XP2 RVA 0x23204e0
void Resource_Consumption::SetResourceReference(const Resource * resourceReference) {
    m_ResourceReference = resourceReference;
}

// Linux XP2 RVA 0x2b74d60
const Technology * Resource_Consumption::GetTechnologyReference() const {
    return m_TechnologyReference;
}

// Linux XP2 RVA 0x2320510
void Resource_Consumption::SetTechnologyReference(const Technology * technologyReference) {
    m_TechnologyReference = technologyReference;
}

} // namespace GameCore::Definition
