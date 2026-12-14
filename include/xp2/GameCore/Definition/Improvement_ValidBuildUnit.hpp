#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidBuildUnit : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2200780
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x22007a0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x223c950
    Improvement_ValidBuildUnit();
    // XP2 declaration 0x223c9b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223c9c0
    void SetIsConsumesCharge(bool consumesCharge);
    // XP2 declaration 0x223c9d0
    void SetIsValidRepairOnly(bool validRepairOnly);
    // XP2 declaration 0x227d870
    // XP2 declaration 0x227d8a0
    virtual ~Improvement_ValidBuildUnit();
    // XP2 declaration 0x2297f70
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298d80
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x22dfff0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cb50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_ImprovementType;  // 0x18
    String::Basic m_UnitType;  // 0x20
    bool m_ConsumesCharge;  // 0x28
    bool m_ValidRepairOnly;  // 0x28
    const GameCore::Definition::Unit * m_UnitReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
