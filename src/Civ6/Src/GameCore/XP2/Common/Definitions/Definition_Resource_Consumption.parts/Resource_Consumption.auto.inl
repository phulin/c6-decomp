#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/ResourcePower.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
namespace GameCore::Definition {
inline void Resource_Consumption::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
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
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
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
