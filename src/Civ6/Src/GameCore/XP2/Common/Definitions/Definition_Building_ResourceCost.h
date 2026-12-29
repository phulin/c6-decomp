#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Building_ResourceCost final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PerTurnMaintenanceCost;
    int32 m_StartProductionCost;
    ::String::Basic m_BuildingType;
    ::String::Basic m_ResourceType;
    const GameCore::Definition::Building * m_BuildingReference;
    const GameCore::Definition::Resource * m_ResourceReference;
public:
    // XP2 declaration 0x2227590
    Building_ResourceCost() = default;
    // XP2 declaration 0x2279630
    // XP2 declaration 0x2279660
    Building_ResourceCost(const GameCore::Definition::Building_ResourceCost &);
    Building_ResourceCost(GameCore::Definition::Building_ResourceCost &&);
    GameCore::Definition::Building_ResourceCost & operator=(const GameCore::Definition::Building_ResourceCost &);
    GameCore::Definition::Building_ResourceCost & operator=(GameCore::Definition::Building_ResourceCost &&);
    // XP2 declaration 0x2287a80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22275f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b1dd0
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ee100
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2b74b40
    int32 GetPerTurnMaintenanceCost() const;
    // XP2 declaration 0x2227600
    void SetPerTurnMaintenanceCost(int32 perTurnMaintenanceCost);
    const char * GetResourceType() const;
    // XP2 declaration 0x21ee120
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2705cf0
    int32 GetStartProductionCost() const;
    // XP2 declaration 0x2227610
    void SetStartProductionCost(int32 startProductionCost);
    // XP2 declaration 0x2705cd0
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287aa0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2705ce0
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x2287ad0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231b030
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_ResourceCost; }

namespace GameCore::Definition {

class Building_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x21ee140
    static GameCore::Definition::Building_ResourceCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee220
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee230
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2705ce0
inline const GameCore::Definition::Resource * Building_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

} // namespace GameCore::Definition
