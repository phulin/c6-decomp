#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

} // namespace GameCore::Definition
