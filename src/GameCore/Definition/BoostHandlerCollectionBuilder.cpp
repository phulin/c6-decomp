#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BoostHandlerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BoostHandler.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec330
GameCore::Definition::BoostHandler * BoostHandlerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22243d0
    auto* row = new BoostHandler();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBehaviorTree(nullptr);
    } else {
        row->SetBehaviorTree(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHandlerId(nullptr);
    } else {
        row->SetHandlerId(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLuaScript(nullptr);
    } else {
        row->SetLuaScript(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOperationName(nullptr);
    } else {
        row->SetOperationName(query->GetText(4));
    }
    row->SetTechBoostType(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUniquenessTag(nullptr);
    } else {
        row->SetUniquenessTag(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetWinnowFunction(nullptr);
    } else {
        row->SetWinnowFunction(query->GetText(7));
    }
    return row;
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
