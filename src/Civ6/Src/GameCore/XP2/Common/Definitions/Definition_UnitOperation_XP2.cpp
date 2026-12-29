#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f090
const char * UnitOperation_XP2::GetTypeName() const {
    return m_OperationType.c_str();
}

// Linux XP2 RVA 0x221d860
GameCore::Definition::UnitOperation_XP2 * UnitOperation_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276150
    auto* row = new UnitOperation_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCO2Production(query->GetInt(1));
    row->SetIsIsDisabled(query->GetBool(2));
    row->SetOperationType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.parts/UnitOperation_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d820
void UnitOperation_XP2::SetOperationType(const char * operationType) {
    if (operationType) {
        m_OperationType = operationType;
        m_OperationTypeHash = GameCore::Utilities::MakeHash(operationType);
    } else {
        m_OperationType.Empty();
        m_OperationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221d920
const char * UnitOperation_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitOperations_XP2";
}

// Linux XP2 RVA 0x221d930
const char * UnitOperation_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CO2Production, IsDisabled, OperationType FROM UnitOperations_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
