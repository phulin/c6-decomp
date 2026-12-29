#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class District_BuildChargeProduction final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PercentProductionPerCharge;
    ::String::Basic m_DistrictType;
    ::String::Basic m_UnitType;
public:
    // XP2 declaration 0x2230390
    District_BuildChargeProduction() = default;
    // XP2 declaration 0x227b140
    // XP2 declaration 0x227b170
    District_BuildChargeProduction(const GameCore::Definition::District_BuildChargeProduction &);
    District_BuildChargeProduction(GameCore::Definition::District_BuildChargeProduction &&);
    GameCore::Definition::District_BuildChargeProduction & operator=(const GameCore::Definition::District_BuildChargeProduction &);
    GameCore::Definition::District_BuildChargeProduction & operator=(GameCore::Definition::District_BuildChargeProduction &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22303f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3650
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2d93720
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5570
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2d93740
    int32 GetPercentProductionPerCharge() const;
    // XP2 declaration 0x2230400
    void SetPercentProductionPerCharge(int32 percentProductionPerCharge);
    // XP2 declaration 0x2d93730
    const char * GetUnitType() const;
    // XP2 declaration 0x21f5590
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ba90
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_BuildChargeProduction; }

namespace GameCore::Definition {

class District_BuildChargeProductionCollectionBuilder {
public:
    // XP2 declaration 0x21f55b0
    static GameCore::Definition::District_BuildChargeProduction * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5670
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5680
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::District_BuildChargeProduction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::District_BuildChargeProduction::SetPercentProductionPerCharge(int32 percentProductionPerCharge) {
    this->m_PercentProductionPerCharge = percentProductionPerCharge;
}
inline void GameCore::Definition::District_BuildChargeProduction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::District_BuildChargeProduction::GetPercentProductionPerCharge() const {
    return m_PercentProductionPerCharge;
}
namespace GameCore::Definition {
inline void District_BuildChargeProduction::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_BuildChargeProduction::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_BuildChargeProduction::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * District_BuildChargeProduction::GetDistrictType() const { return m_DistrictType.c_str(); }
}
namespace GameCore::Definition {
inline const char * District_BuildChargeProduction::GetUnitType() const { return m_UnitType.c_str(); }
}
namespace GameCore::Definition {
}
