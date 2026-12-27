#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/StrategyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "au/GameCore/Definition/StrategyCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218c60
GameCore::Definition::Strategy * StrategyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226ff60
    auto* row = new Strategy();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumConditionsNeeded(query->GetInt(1));
    row->SetStrategyType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetVictoryType(nullptr);
    } else {
        row->SetVictoryType(query->GetText(3));
    }
    return row;
}





} // namespace GameCore::Definition
