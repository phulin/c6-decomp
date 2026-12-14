#include "Database/Interfaces.hpp"
#include "GameCore/Congress/Manager.hpp"
#include <memory>
#include "GameCore/Definition/ResolutionCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2214d40
Resolution* ResolutionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Resolution>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAILuaTargetChooser(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetAITargetChooser(query->ColumnType(2) == Database::Null ? nullptr : query->GetText(2));
    row->SetEarliestEra(query->ColumnType(3) == Database::Null ? nullptr : query->GetText(3));
    row->SetEffect1Description(query->ColumnType(4) == Database::Null ? nullptr : query->GetText(4));
    row->SetEffect2Description(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetIsInjectionOnly(query->GetBool(6));
    row->SetLatestEra(query->ColumnType(7) == Database::Null ? nullptr : query->GetText(7));
    row->SetName(query->GetText(8));
    row->SetResolutionType(query->GetText(9));
    row->SetTargetKind(query->GetText(10));
    row->SetValidationLua(query->ColumnType(11) == Database::Null ? nullptr : query->GetText(11));
    return row.release();
}

// Linux XP2 RVA 0x2215000
const char* ResolutionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resolutions";
}

// Linux XP2 RVA 0x2215010
const char* ResolutionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AILuaTargetChooser, AITargetChooser, EarliestEra, Effect1Description, "
           "Effect2Description, InjectionOnly, LatestEra, Name, ResolutionType, TargetKind, ValidationLua FROM "
           "Resolutions ORDER BY rowid";
}

} // namespace GameCore::Definition
