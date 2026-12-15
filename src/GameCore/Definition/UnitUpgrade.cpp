#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e250
void UnitUpgrade::SetUnit(const char* unit) {
    m_Unit = unit ? unit : "";
    m_UnitHash = unit ? GameCore::Utilities::MakeHash(unit) : 0;
}

// Linux XP2 RVA 0x221e290
void UnitUpgrade::SetUpgradeUnit(const char* upgradeUnit) {
    m_UpgradeUnit = upgradeUnit ? upgradeUnit : "";
}

// Linux XP2 RVA 0x2276d40
UnitUpgrade::UnitUpgrade() = default;

// Linux XP2 RVA 0x2281a40
// Linux XP2 RVA 0x2281a70
UnitUpgrade::~UnitUpgrade() = default;

// Linux XP2 RVA 0x231f230
void UnitUpgrade::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2323c80
    [[nodiscard]] std::int32_t UnitUpgrade::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2276da0
    void UnitUpgrade::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2316d60
    void UnitUpgrade::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x21d5610
    [[nodiscard]] const Unit* UnitUpgrade::GetUnitReference() const { return m_UnitReference; }

    // Linux XP2 RVA 0x2325720
    void UnitUpgrade::SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    // Linux XP2 RVA 0x2325750
    void UnitUpgrade::SetUpgradeUnitReference(const Unit* upgradeUnitReference) { m_UpgradeUnitReference = upgradeUnitReference; }

    // Linux XP2 RVA 0x285fa30
    [[nodiscard]] const Unit* UnitUpgrade::GetUpgradeUnitReference() const { return m_UpgradeUnitReference; }

}
