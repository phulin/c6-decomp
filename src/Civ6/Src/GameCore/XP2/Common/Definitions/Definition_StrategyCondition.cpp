#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StrategyCondition.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218d70
void StrategyCondition::SetConditionFunction(const char * conditionFunction) {
    if (conditionFunction) {
        m_ConditionFunction = conditionFunction;
        m_ConditionFunctionHash = GameCore::Utilities::MakeHash(conditionFunction);
    } else {
        m_ConditionFunction.Clear();
        m_ConditionFunctionHash = 0;
    }
}

// Linux XP2 RVA 0x2218df0
void StrategyCondition::SetStrategyType(const char * strategyType) {
    if (strategyType) m_StrategyType = strategyType;
    else m_StrategyType.Clear();
}

// Linux XP2 RVA 0x2218e50
void StrategyCondition::SetStringValue(const char * stringValue) {
    if (stringValue) m_StringValue = stringValue;
    else m_StringValue.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/StrategyConditionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218eb0
GameCore::Definition::StrategyCondition * StrategyConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2270490
    auto* row = new StrategyCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetConditionFunction(nullptr);
    } else {
        row->SetConditionFunction(query->GetText(1));
    }
    row->SetIsDisqualifier(query->GetBool(2));
    row->SetIsExclusive(query->GetBool(3));
    row->SetIsForbidden(query->GetBool(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetStrategyType(nullptr);
    } else {
        row->SetStrategyType(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetStringValue(nullptr);
    } else {
        row->SetStringValue(query->GetText(6));
    }
    row->SetThresholdValue(query->GetInt(7));
    return row;
}

} // namespace GameCore::Definition
