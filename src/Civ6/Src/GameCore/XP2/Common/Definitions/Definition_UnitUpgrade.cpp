#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitUpgradeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325700
    static const char * GetPropertySql();
    // XP2 declaration 0x2325710
    static void AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * unitReference);
};

inline const char * UnitUpgradeUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitUpgrades as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitUpgradeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitUpgrade * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

class UnitUpgradeUpgradeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325730
    static const char * GetPropertySql();
    // XP2 declaration 0x2325740
    static void AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * upgradeUnitReference);
};

inline const char * UnitUpgradeUpgradeUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitUpgrades as T2 on T2.UpgradeUnit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitUpgradeUpgradeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitUpgrade * row, const GameCore::Definition::Unit * value) {
    row->SetUpgradeUnitReference(value);
}

// Linux XP2 RVA 0x221e2b0
GameCore::Definition::UnitUpgrade * UnitUpgradeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276d40
    auto* row = new UnitUpgrade();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetUnit(query->GetText(1));
    row->SetUpgradeUnit(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22120b0
void ResolveReferences_UnitUpgradeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitUpgradeCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120c0
void ResolveReferences_UnitUpgradeUpgradeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitUpgradeCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitUpgradeUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgrade.auto.inl"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x221e350
const char * UnitUpgradeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitUpgrades";
}

// Linux XP2 RVA 0x221e360
const char * UnitUpgradeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Unit, UpgradeUnit FROM UnitUpgrades ORDER BY rowid";
}

} // namespace GameCore::Definition
