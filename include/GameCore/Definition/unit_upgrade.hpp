#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitUpgrade : public IProperties {
public:
    const Unit* m_UpgradeUnitReference{};

    // Linux XP2 RVA 0x285fa30
    [[nodiscard]] const Unit* GetUpgradeUnitReference() const { return m_UpgradeUnitReference; }

public:
    // XP2 declaration 0x21d5610
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x221e250
    void SetUnit(const char * unit);
    // XP2 declaration 0x221e290
    void SetUpgradeUnit(const char * upgradeUnit);
    // XP2 declaration 0x2276d40
    static void Construct();
    // XP2 declaration 0x2276da0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2281a40
    // XP2 declaration 0x2281a70
    void Destruct();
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
};
}
