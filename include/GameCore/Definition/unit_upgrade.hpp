#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitUpgrade : public IProperties {
public:
    std::string m_Unit{};
    std::uint32_t m_UnitHash{};
    std::string m_UpgradeUnit{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x2323c80
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2276da0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2316d60
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x21d5610
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }
    // Linux XP2 RVA 0x2325720
    void SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }
    // Linux XP2 RVA 0x2325750
    void SetUpgradeUnitReference(const Unit* upgradeUnitReference) { m_UpgradeUnitReference = upgradeUnitReference; }

    const Unit* m_UpgradeUnitReference{};

    // Linux XP2 RVA 0x285fa30
    [[nodiscard]] const Unit* GetUpgradeUnitReference() const { return m_UpgradeUnitReference; }

    void SetUnit(const char * unit);
    void SetUpgradeUnit(const char * upgradeUnit);
    // XP2 declaration 0x2276d40
    static void Construct();
    // XP2 declaration 0x2281a40
    // XP2 declaration 0x2281a70
    void Destruct();
    // XP2 declaration 0x231f230
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
