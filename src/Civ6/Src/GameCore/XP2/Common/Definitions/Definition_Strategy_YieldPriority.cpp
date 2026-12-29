#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2321e80
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

inline const char * Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join Strategy_YieldPriorities as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy_YieldPriority * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}

class Strategy_YieldPriorityYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321ea0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321eb0
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Strategy_YieldPriorityYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Strategy_YieldPriorities as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Strategy_YieldPriorityYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy_YieldPriority * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x2219160
void Strategy_YieldPriority::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x22191c0
void Strategy_YieldPriority::SetStrategyType(const char * strategyType) {
    if (strategyType) m_StrategyType = strategyType;
    else m_StrategyType.Clear();
}

// Linux XP2 RVA 0x2219220
void Strategy_YieldPriority::SetYieldType(const char * yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.Clear();
}

// Linux XP2 RVA 0x2219280
GameCore::Definition::Strategy_YieldPriority * Strategy_YieldPriorityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22706d0
    auto* row = new Strategy_YieldPriority();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPercentageDelta(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPseudoYieldType(nullptr);
    } else {
        row->SetPseudoYieldType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetStrategyType(nullptr);
    } else {
        row->SetStrategyType(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetYieldType(nullptr);
    } else {
        row->SetYieldType(query->GetText(4));
    }
    return row;
}

// Linux XP2 RVA 0x2211c40
void ResolveReferences_Strategy_YieldPriorityPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Strategy_YieldPriorityCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c50
void ResolveReferences_Strategy_YieldPriorityYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Strategy_YieldPriorityCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Strategy_YieldPriorityYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x22193c0
const char * Strategy_YieldPriorityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Strategy_YieldPriorities";
}

// Linux XP2 RVA 0x22193d0
const char * Strategy_YieldPriorityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PercentageDelta, PseudoYieldType, StrategyType, YieldType FROM "
           "Strategy_YieldPriorities ORDER BY rowid";
}

} // namespace GameCore::Definition
