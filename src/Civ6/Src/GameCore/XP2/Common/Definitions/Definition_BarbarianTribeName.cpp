#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BarbarianTribeNameAttackCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> > {
public:
    // XP2 declaration 0x2283b20
    static const char * GetPropertySql();
    // XP2 declaration 0x2283b50
    static void AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};

inline const char * BarbarianTribeNameAttackCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianAttackForces as T1 "
           "inner join BarbarianTribeForces as T2 on T2.AttackForceType = T1.AttackForceType "
           "inner join BarbarianTribeNames as T3 on T3.TribeNameType = T2.SpecificTribeType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BarbarianTribeNameAttackCollectionPropertyBuilder::AssignProperty(BarbarianTribeName * barbarianTribeName, BarbarianAttackForceReferenceCollection && attackCollection) {
    barbarianTribeName->SetAttackCollection(std::move(attackCollection));
}

class BarbarianTribeNameTribeTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283b70
    static const char * GetPropertySql();
    // XP2 declaration 0x2283bd0
    static void AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, const GameCore::Definition::BarbarianTribe * tribeTypeReference);
};

inline const char * BarbarianTribeNameTribeTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribes as T1 "
           "inner join BarbarianTribeNames as T2 on T2.TribeType = T1.TribeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BarbarianTribeNameTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribeName * row, const GameCore::Definition::BarbarianTribe * value) {
    row->SetTribeTypeReference(value);
}

// Linux XP2 RVA 0x21ea170
void BarbarianTribeName::SetRaidingBehaviorTree(const char * raidingBehaviorTree) {
    if (raidingBehaviorTree) m_RaidingBehaviorTree = raidingBehaviorTree;
    else m_RaidingBehaviorTree.Clear();
}

// Linux XP2 RVA 0x21ea1d0
void BarbarianTribeName::SetScoutingBehaviorTree(const char * scoutingBehaviorTree) {
    if (scoutingBehaviorTree) m_ScoutingBehaviorTree = scoutingBehaviorTree;
    else m_ScoutingBehaviorTree.Clear();
}

// Linux XP2 RVA 0x231ae50
const char * BarbarianTribeName::GetTypeName() const {
    return m_TribeNameType.c_str();
}

// Linux XP2 RVA 0x21ea2b0
BarbarianTribeName * BarbarianTribeNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222570
    auto* row = new BarbarianTribeName();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNumMilitary(Optional<int>(nullptr));
    } else {
        row->SetNumMilitary(Optional<int>(query->GetInt(1)));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNumScouts(Optional<int>(nullptr));
    } else {
        row->SetNumScouts(Optional<int>(query->GetInt(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPercentRangedUnits(Optional<int>(nullptr));
    } else {
        row->SetPercentRangedUnits(Optional<int>(query->GetInt(3)));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRaidingBehaviorTree(nullptr);
    } else {
        row->SetRaidingBehaviorTree(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRaidingBoldness(Optional<int>(nullptr));
    } else {
        row->SetRaidingBoldness(Optional<int>(query->GetInt(5)));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetScoutingBehaviorTree(nullptr);
    } else {
        row->SetScoutingBehaviorTree(query->GetText(6));
    }
    row->SetTribeDisplayName(query->GetText(7));
    row->SetTribeNameType(query->GetText(8));
    row->SetTribeType(query->GetText(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTurnsToWarriorSpawn(Optional<int>(nullptr));
    } else {
        row->SetTurnsToWarriorSpawn(Optional<int>(query->GetInt(10)));
    }
    return row;
}

// Linux XP2 RVA 0x21ea610
void ResolveReferences_BarbarianTribeNameAttackCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeNameCollection & rows, const GameCore::Definition::BarbarianAttackForceCollection & targets) {
    BarbarianTribeNameAttackCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ea620
void ResolveReferences_BarbarianTribeNameTribeTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeNameCollection & rows, const GameCore::Definition::BarbarianTribeCollection & targets) {
    BarbarianTribeNameTribeTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea230
void BarbarianTribeName::SetTribeDisplayName(const char * tribeDisplayName) {
    if (tribeDisplayName) m_TribeDisplayName = tribeDisplayName;
    else m_TribeDisplayName.Empty();
}

// Linux XP2 RVA 0x21ea250
void BarbarianTribeName::SetTribeNameType(const char * tribeNameType) {
    if (tribeNameType) {
        m_TribeNameType = tribeNameType;
        m_TribeNameTypeHash = GameCore::Utilities::MakeHash(tribeNameType);
    } else {
        m_TribeNameType.Empty();
        m_TribeNameTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ea290
void BarbarianTribeName::SetTribeType(const char * tribeType) {
    if (tribeType) m_TribeType = tribeType;
    else m_TribeType.Empty();
}

// Linux XP2 RVA 0x21ea5f0
const char * BarbarianTribeNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribeNames";
}

// Linux XP2 RVA 0x21ea600
const char * BarbarianTribeNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumMilitary, NumScouts, PercentRangedUnits, RaidingBehaviorTree, RaidingBoldness, "
           "ScoutingBehaviorTree, TribeDisplayName, TribeNameType, TribeType, TurnsToWarriorSpawn FROM "
           "BarbarianTribeNames ORDER BY rowid";
}

} // namespace GameCore::Definition
