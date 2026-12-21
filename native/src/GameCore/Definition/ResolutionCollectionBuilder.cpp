#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ResolutionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Resolution.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2214d40
GameCore::Definition::Resolution * ResolutionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226b060
    auto* row = new Resolution();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAILuaTargetChooser(nullptr);
    } else {
        row->SetAILuaTargetChooser(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAITargetChooser(nullptr);
    } else {
        row->SetAITargetChooser(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEarliestEra(nullptr);
    } else {
        row->SetEarliestEra(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEffect1Description(nullptr);
    } else {
        row->SetEffect1Description(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEffect2Description(nullptr);
    } else {
        row->SetEffect2Description(query->GetText(5));
    }
    row->SetIsInjectionOnly(query->GetBool(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLatestEra(nullptr);
    } else {
        row->SetLatestEra(query->GetText(7));
    }
    row->SetName(query->GetText(8));
    row->SetResolutionType(query->GetText(9));
    row->SetTargetKind(query->GetText(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetValidationLua(nullptr);
    } else {
        row->SetValidationLua(query->GetText(11));
    }
    return row;
}

// Linux XP2 RVA 0x2215000
const char * ResolutionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resolutions";
}

// Linux XP2 RVA 0x2215010
const char * ResolutionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AILuaTargetChooser, AITargetChooser, EarliestEra, Effect1Description, "
           "Effect2Description, InjectionOnly, LatestEra, Name, ResolutionType, TargetKind, ValidationLua FROM "
           "Resolutions ORDER BY rowid";
}

} // namespace GameCore::Definition
