#pragma once
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ResourcePower.inl"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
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
inline void Resource_Consumption::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Resource_Consumption::~Resource_Consumption() = default;
}
namespace GameCore::Definition {
inline int32 Resource_Consumption::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Resource_Consumption::GetTypeHash() const {
    return m_ResourceTypeHash;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetIsAccumulate(bool accumulate) {
    m_Accumulate = accumulate;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetBaseExtractionRate(int32 baseExtractionRate) {
    m_BaseExtractionRate = baseExtractionRate;
}
}
namespace GameCore::Definition {
inline int32 Resource_Consumption::GetCO2perkWh() const {
    return m_CO2perkWh;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetCO2perkWh(int32 cO2perkWh) {
    m_CO2perkWh = cO2perkWh;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetImprovedExtractionRate(int32 improvedExtractionRate) {
    m_ImprovedExtractionRate = improvedExtractionRate;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetPowerProvided(int32 powerProvided) {
    m_PowerProvided = powerProvided;
}
}
namespace GameCore::Definition {
inline uint32 Resource_Consumption::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Empty();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}
}
namespace GameCore::Definition {
inline int32 Resource_Consumption::GetStockpileCap() const {
    return m_StockpileCap;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetStockpileCap(int32 stockpileCap) {
    m_StockpileCap = stockpileCap;
}
}
namespace GameCore::Definition {
inline const Resource * Resource_Consumption::GetResourceReference() const {
    return m_ResourceReference;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetResourceReference(const Resource * resourceReference) {
    m_ResourceReference = resourceReference;
}
}
namespace GameCore::Definition {
inline const Technology * Resource_Consumption::GetTechnologyReference() const {
    return m_TechnologyReference;
}
}
namespace GameCore::Definition {
inline void Resource_Consumption::SetTechnologyReference(const Technology * technologyReference) {
    m_TechnologyReference = technologyReference;
}
}
