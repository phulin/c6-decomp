#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/PlotEvalCondition.cpp.h"

// Linux XP2 RVA 0x2113010
int32 GameCore::Definition::PlotEvalCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22050f0
void PlotEvalCondition::SetGoodTooltipString(const char * goodTooltipString) {
    if (goodTooltipString) m_GoodTooltipString = goodTooltipString;
    else m_GoodTooltipString.Clear();
}

// Linux XP2 RVA 0x2205150
void PlotEvalCondition::SetPoorTooltipString(const char * poorTooltipString) {
    if (poorTooltipString) m_PoorTooltipString = poorTooltipString;
    else m_PoorTooltipString.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/PlotEvalConditionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22051b0
GameCore::Definition::PlotEvalCondition * PlotEvalConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22415a0
    auto* row = new PlotEvalCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetConditionType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGoodTooltipString(nullptr);
    } else {
        row->SetGoodTooltipString(query->GetText(2));
    }
    row->SetGoodValue(query->GetInt(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPoorTooltipString(nullptr);
    } else {
        row->SetPoorTooltipString(query->GetText(4));
    }
    row->SetPoorValue(query->GetInt(5));
    row->SetValue(query->GetInt(6));
    return row;
}

} // namespace GameCore::Definition
