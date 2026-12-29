#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.parts/Era_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231be80
const char * Era_XP2::GetTypeName() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x21f8150
Era_XP2 * Era_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2232f10
    auto* row = new Era_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraScoreThresholdShift(nullptr);
    } else {
        row->SetEraScoreThresholdShift(query->GetInt(1));
    }
    row->SetEraType(query->GetText(2));
    row->SetGrievanceDecayRate(query->GetInt(3));
    row->SetTensionDecayRate(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTradeRouteMinimumEndTurnChange(nullptr);
    } else {
        row->SetTradeRouteMinimumEndTurnChange(query->GetInt(5));
    }
    return row;
}

// Linux XP2 RVA 0x21f8110
void Era_XP2::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f82d0
const char * Era_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras_XP2";
}

// Linux XP2 RVA 0x21f82e0
const char * Era_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraScoreThresholdShift, EraType, GrievanceDecayRate, TensionDecayRate, "
           "TradeRouteMinimumEndTurnChange FROM Eras_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
