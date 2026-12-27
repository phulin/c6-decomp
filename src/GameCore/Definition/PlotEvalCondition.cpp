#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/PlotEvalCondition.cpp.h"



// Linux XP2 RVA 0x2113010
int32 GameCore::Definition::PlotEvalCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

















namespace GameCore::Definition {





// Linux XP2 RVA 0x22050b0
void PlotEvalCondition::SetConditionType(const char * conditionType) {
    if (conditionType) {
        m_ConditionType = conditionType;
        m_ConditionTypeHash = GameCore::Utilities::MakeHash(conditionType);
    } else {
        m_ConditionType.Empty();
        m_ConditionTypeHash = 0;
    }
}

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
