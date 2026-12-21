#include "String/BasicT.inl"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2276da0
void GameCore::Definition::UnitUpgrade::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2316d60
void GameCore::Definition::UnitUpgrade::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2323c80
int32 GameCore::Definition::UnitUpgrade::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5610
const GameCore::Definition::Unit * UnitUpgrade::GetUnitReference() const { return m_UnitReference; }

// Linux XP2 RVA 0x221e250
void UnitUpgrade::SetUnit(const char * unit) {
    if (unit) {
        m_Unit = unit;
        m_UnitHash = GameCore::Utilities::MakeHash(unit);
    } else {
        m_Unit.Empty();
        m_UnitHash = 0;
    }
}

// Linux XP2 RVA 0x221e290
void UnitUpgrade::SetUpgradeUnit(const char * upgradeUnit) {
    if (upgradeUnit) {
        m_UpgradeUnit = upgradeUnit;
    } else {
        m_UpgradeUnit.Empty();
    }
}

// Linux XP2 RVA 0x231f230
void UnitUpgrade::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2325720
void UnitUpgrade::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }

// Linux XP2 RVA 0x2325750
void UnitUpgrade::SetUpgradeUnitReference(const GameCore::Definition::Unit * upgradeUnitReference) { m_UpgradeUnitReference = upgradeUnitReference; }

// Linux XP2 RVA 0x285fa30
const GameCore::Definition::Unit * UnitUpgrade::GetUpgradeUnitReference() const { return m_UpgradeUnitReference; }

// Linux XP2 RVA 0x2276d40
UnitUpgrade::UnitUpgrade() = default;

// Linux XP2 RVA 0x2281a40
// Linux XP2 RVA 0x2281a70
UnitUpgrade::~UnitUpgrade() = default;

} // namespace GameCore::Definition
