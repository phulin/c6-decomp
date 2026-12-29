#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnTimer.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ad20
GameCore::Definition::TurnTimer * TurnTimerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2273220
    auto* row = new TurnTimer();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetName(query->GetText(2));
    row->SetTurnTimerType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x221aca0
void TurnTimer::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x221acc0
void TurnTimer::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221ace0
void TurnTimer::SetTurnTimerType(const char * turnTimerType) {
    if (turnTimerType) {
        m_TurnTimerType = turnTimerType;
        m_TurnTimerTypeHash = GameCore::Utilities::MakeHash(turnTimerType);
    } else {
        m_TurnTimerType.Empty();
        m_TurnTimerTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221ade0
const char * TurnTimerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnTimers";
}

// Linux XP2 RVA 0x221adf0
const char * TurnTimerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Name, TurnTimerType FROM TurnTimers ORDER BY rowid";
}

} // namespace GameCore::Definition
