#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeForce.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9f90
void BarbarianTribeForce::SetSpecificTribeType(const char * specificTribeType) {
    if (specificTribeType) m_SpecificTribeType = specificTribeType;
    else m_SpecificTribeType.Clear();
}

// Linux XP2 RVA 0x21e9ff0
void BarbarianTribeForce::SetTribeType(const char * tribeType) {
    if (tribeType) m_TribeType = tribeType;
    else m_TribeType.Clear();
}

// Linux XP2 RVA 0x21ea050
GameCore::Definition::BarbarianTribeForce * BarbarianTribeForceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22224e0
    auto* row = new BarbarianTribeForce();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAttackForceType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSpecificTribeType(nullptr);
    } else {
        row->SetSpecificTribeType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTribeType(nullptr);
    } else {
        row->SetTribeType(query->GetText(3));
    }
    return row;
}

// Linux XP2 RVA 0x21e9f70
void BarbarianTribeForce::SetAttackForceType(const char * attackForceType) {
    if (attackForceType) {
        m_AttackForceType = attackForceType;
    } else {
        m_AttackForceType.Empty();
    }
}

// Linux XP2 RVA 0x21ea150
const char * BarbarianTribeForceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribeForces";
}

// Linux XP2 RVA 0x21ea160
const char * BarbarianTribeForceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackForceType, SpecificTribeType, TribeType FROM BarbarianTribeForces ORDER BY rowid";
}

} // namespace GameCore::Definition
