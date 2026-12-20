#include "GameCore/Definition/BoostHandlerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BoostHandler.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec330
GameCore::Definition::BoostHandler * BoostHandlerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<BoostHandler>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBehaviorTree(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetHandlerId(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetLuaScript(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetOperationName(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetTechBoostType(query->GetText(5));
    row->SetUniquenessTag(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetWinnowFunction(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    return row.release();
}

// Linux XP2 RVA 0x21ec540
const char * BoostHandlerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BoostHandlers";
}

// Linux XP2 RVA 0x21ec550
const char * BoostHandlerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BehaviorTree, HandlerId, LuaScript, OperationName, TechBoostType, UniquenessTag, "
           "WinnowFunction FROM BoostHandlers ORDER BY rowid";
}

} // namespace GameCore::Definition
