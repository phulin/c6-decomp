#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.parts/Era_XP1.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231be20
const char * Era_XP1::GetTypeName() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x21f7f80
Era_XP1 * Era_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2232e80
    auto* row = new Era_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEraType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGameEraMaximumTurns(nullptr);
    } else {
        row->SetGameEraMaximumTurns(query->GetInt(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGameEraMinimumTurns(nullptr);
    } else {
        row->SetGameEraMinimumTurns(query->GetInt(3));
    }
    row->SetLiberatedEnvoys(query->GetInt(4));
    return row;
}

// Linux XP2 RVA 0x21f7f40
void Era_XP1::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f80f0
const char * Era_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras_XP1";
}

// Linux XP2 RVA 0x21f8100
const char * Era_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraType, GameEraMaximumTurns, GameEraMinimumTurns, LiberatedEnvoys FROM Eras_XP1 ORDER"
           " BY rowid";
}

} // namespace GameCore::Definition
