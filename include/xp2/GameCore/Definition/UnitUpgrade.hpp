#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitUpgrade : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d5610
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x221e250
    void SetUnit(const char * unit);
    // XP2 declaration 0x221e290
    void SetUpgradeUnit(const char * upgradeUnit);
    // XP2 declaration 0x2276d40
    UnitUpgrade();
    // XP2 declaration 0x2276da0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2281a40
    // XP2 declaration 0x2281a70
    virtual ~UnitUpgrade();
    // XP2 declaration 0x2316d60
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f230
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2323c80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2325720
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x2325750
    void SetUpgradeUnitReference(const GameCore::Definition::Unit * upgradeUnitReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_UnitHash;  // 0x18
    String::Basic m_Unit;  // 0x20
    String::Basic m_UpgradeUnit;  // 0x28
    const GameCore::Definition::Unit * m_UnitReference;  // 0x30
    const GameCore::Definition::Unit * m_UpgradeUnitReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
