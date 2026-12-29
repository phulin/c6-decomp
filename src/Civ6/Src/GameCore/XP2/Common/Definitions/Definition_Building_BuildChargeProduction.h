#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Building_BuildChargeProduction final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PercentProductionPerCharge;
    ::String::Basic m_BuildingType;
    ::String::Basic m_UnitType;
public:
    // XP2 declaration 0x2226eb0
    Building_BuildChargeProduction() = default;
    // XP2 declaration 0x22794a0
    // XP2 declaration 0x22794d0
    Building_BuildChargeProduction(const GameCore::Definition::Building_BuildChargeProduction &);
    Building_BuildChargeProduction(GameCore::Definition::Building_BuildChargeProduction &&);
    GameCore::Definition::Building_BuildChargeProduction & operator=(const GameCore::Definition::Building_BuildChargeProduction &);
    GameCore::Definition::Building_BuildChargeProduction & operator=(GameCore::Definition::Building_BuildChargeProduction &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2226f10
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b11d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2d7ef20
    const char * GetBuildingType() const;
    // XP2 declaration 0x21eda60
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2d7ef40
    int32 GetPercentProductionPerCharge() const;
    // XP2 declaration 0x2226f20
    void SetPercentProductionPerCharge(int32 percentProductionPerCharge);
    // XP2 declaration 0x2d7ef30
    const char * GetUnitType() const;
    // XP2 declaration 0x21eda80
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231aff0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_BuildChargeProduction; }

namespace GameCore::Definition {

class Building_BuildChargeProductionCollectionBuilder {
public:
    // XP2 declaration 0x21edaa0
    static GameCore::Definition::Building_BuildChargeProduction * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21edb60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21edb70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Building_BuildChargeProduction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_BuildChargeProduction::SetPercentProductionPerCharge(int32 percentProductionPerCharge) {
    this->m_PercentProductionPerCharge = percentProductionPerCharge;
}
inline void GameCore::Definition::Building_BuildChargeProduction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Building_BuildChargeProduction::GetPercentProductionPerCharge() const {
    return m_PercentProductionPerCharge;
}
namespace GameCore::Definition {
inline void Building_BuildChargeProduction::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_BuildChargeProduction::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_BuildChargeProduction::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Building_BuildChargeProduction::GetBuildingType() const { return m_BuildingType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Building_BuildChargeProduction::GetUnitType() const { return m_UnitType.c_str(); }
}
namespace GameCore::Definition {
}
