#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~District_BuildChargeProduction();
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
