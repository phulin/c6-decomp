#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StrategyConditionStrategyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2321e50
    static void AssignProperty(GameCore::Definition::StrategyCondition * strategyCondition, const GameCore::Definition::Strategy * strategyReference);
};

inline const char * StrategyConditionStrategyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Strategies as T1 "
           "inner join StrategyConditions as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StrategyConditionStrategyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StrategyCondition * row, const GameCore::Definition::Strategy * value) {
    row->SetStrategyReference(value);
}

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

// Linux XP2 RVA 0x2211c60
void ResolveReferences_StrategyConditionStrategyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyConditionCollection & rows, const GameCore::Definition::StrategyCollection & targets) {
    StrategyConditionStrategyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219040
const char * StrategyConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StrategyConditions";
}

// Linux XP2 RVA 0x2219050
const char * StrategyConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConditionFunction, Disqualifier, Exclusive, Forbidden, StrategyType, StringValue, "
           "ThresholdValue FROM StrategyConditions ORDER BY rowid";
}

} // namespace GameCore::Definition
