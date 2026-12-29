#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22190a0
GameCore::Definition::Strategy_Priority * Strategy_PriorityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2270660
    auto* row = new Strategy_Priority();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetListType(query->GetText(1));
    row->SetStrategyType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219060
void Strategy_Priority::SetListType(const char * listType) {
    if (listType) {
        m_ListType = listType;
    } else {
        m_ListType.Empty();
    }
}

// Linux XP2 RVA 0x2219080
void Strategy_Priority::SetStrategyType(const char * strategyType) {
    if (strategyType) {
        m_StrategyType = strategyType;
    } else {
        m_StrategyType.Empty();
    }
}

// Linux XP2 RVA 0x2219140
const char * Strategy_PriorityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Strategy_Priorities";
}

// Linux XP2 RVA 0x2219150
const char * Strategy_PriorityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ListType, StrategyType FROM Strategy_Priorities ORDER BY rowid";
}

} // namespace GameCore::Definition
