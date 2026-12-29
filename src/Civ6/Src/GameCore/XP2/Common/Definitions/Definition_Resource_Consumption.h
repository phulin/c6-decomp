#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Resource_Consumption final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ResourceTypeHash;
    int32 m_BaseExtractionRate;
    int32 m_CO2perkWh;
    int32 m_ImprovedExtractionRate;
    int32 m_PowerProvided;
    int32 m_StockpileCap;
    ::String::Basic m_ResourceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ObsoleteTech;
    bool m_Accumulate : 1;
    const GameCore::Definition::Resource * m_ResourceReference;
    const GameCore::Definition::Technology * m_TechnologyReference;
public:
    // XP2 declaration 0x226c610
    Resource_Consumption() = default;
    // XP2 declaration 0x227fdd0
    // XP2 declaration 0x227fe00
    Resource_Consumption(const GameCore::Definition::Resource_Consumption &);
    Resource_Consumption(GameCore::Definition::Resource_Consumption &&);
    GameCore::Definition::Resource_Consumption & operator=(const GameCore::Definition::Resource_Consumption &);
    GameCore::Definition::Resource_Consumption & operator=(GameCore::Definition::Resource_Consumption &&);
    // XP2 declaration 0x23204c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226c670
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fdcf0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e34b0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231de60
    const char * GetTypeName() const;
    // XP2 declaration 0x20e0290
    bool IsAccumulate() const;
    // XP2 declaration 0x226c680
    void SetIsAccumulate(bool accumulate);
    // XP2 declaration 0x2b74a60
    int32 GetBaseExtractionRate() const;
    // XP2 declaration 0x226c690
    void SetBaseExtractionRate(int32 baseExtractionRate);
    // XP2 declaration 0x2973ef0
    int32 GetCO2perkWh() const;
    // XP2 declaration 0x226c6a0
    void SetCO2perkWh(int32 cO2perkWh);
    // XP2 declaration 0x21d5f90
    int32 GetImprovedExtractionRate() const;
    // XP2 declaration 0x226c6b0
    void SetImprovedExtractionRate(int32 improvedExtractionRate);
    const char * GetObsoleteTech() const;
    // XP2 declaration 0x2215a80
    void SetObsoleteTech(const char * obsoleteTech);
    // XP2 declaration 0x20ded40
    int32 GetPowerProvided() const;
    // XP2 declaration 0x226c6c0
    void SetPowerProvided(int32 powerProvided);
    const char * GetResourceType() const;
    // XP2 declaration 0x20ded50
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x2215ae0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x242c6d0
    int32 GetStockpileCap() const;
    // XP2 declaration 0x226c6d0
    void SetStockpileCap(int32 stockpileCap);
    // XP2 declaration 0x21d6900
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x23204e0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x2b74d60
    const GameCore::Definition::Technology * GetTechnologyReference() const;
    // XP2 declaration 0x2320510
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x231de30
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_Consumption; }

namespace GameCore::Definition {

class Resource_ConsumptionCollectionBuilder {
public:
    // XP2 declaration 0x2215b20
    static GameCore::Definition::Resource_Consumption * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215c90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215ca0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20ded40
inline int32 Resource_Consumption::GetPowerProvided() const {
    return m_PowerProvided;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
namespace GameCore::Definition {
inline void Resource_Consumption::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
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

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e0290
inline bool Resource_Consumption::IsAccumulate() const {
    return m_Accumulate;
}

// Linux XP2 RVA 0x2b74a60
inline int32 Resource_Consumption::GetBaseExtractionRate() const {
    return m_BaseExtractionRate;
}

// Linux XP2 RVA 0x21d5f90
inline int32 Resource_Consumption::GetImprovedExtractionRate() const {
    return m_ImprovedExtractionRate;
}

// Linux XP2 RVA 0x231de60
inline const char * Resource_Consumption::GetTypeName() const {
    return m_ResourceType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x22119b0
void ResolveReferences_Resource_ConsumptionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & resource_Consumption, const GameCore::Definition::ResourceCollection & resourceDefinitions);
// XP2 declaration 0x22119c0
void ResolveReferences_Resource_ConsumptionTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & resource_Consumption, const GameCore::Definition::TechnologyCollection & technologyDefinitions);

} // namespace GameCore::Definition
