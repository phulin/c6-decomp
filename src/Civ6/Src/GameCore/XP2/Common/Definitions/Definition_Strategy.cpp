#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StrategyConditionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyConditionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition> > {
public:
    // XP2 declaration 0x2321330
    static const char * GetPropertySql();
    // XP2 declaration 0x23213c0
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection);
};

inline const char * StrategyConditionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StrategyConditions as T1 "
           "inner join Strategies as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void StrategyConditionCollectionPropertyBuilder::AssignProperty(Strategy * strategy, StrategyConditionReferenceCollection && conditionCollection) {
    strategy->SetConditionCollection(std::move(conditionCollection));
}

class StrategyPriorityCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyPriorityCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> > {
public:
    // XP2 declaration 0x23216b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321740
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection);
};

inline const char * StrategyPriorityCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Strategy_Priorities as T1 "
           "inner join Strategies as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void StrategyPriorityCollectionPropertyBuilder::AssignProperty(Strategy * strategy, Strategy_PriorityReferenceCollection && priorityCollection) {
    strategy->SetPriorityCollection(std::move(priorityCollection));
}

class StrategyVictoryReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyVictoryReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321a30
    static const char * GetPropertySql();
    // XP2 declaration 0x2321a90
    static void AssignProperty(GameCore::Definition::Strategy * strategy, const GameCore::Definition::Victory * victoryReference);
};

inline const char * StrategyVictoryReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Victories as T1 "
           "inner join Strategies as T2 on T2.VictoryType = T1.VictoryType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StrategyVictoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy * row, const GameCore::Definition::Victory * value) {
    row->SetVictoryReference(value);
}

class StrategyYieldCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> > {
public:
    // XP2 declaration 0x2321ac0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321b50
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection);
};

inline const char * StrategyYieldCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Strategy_YieldPriorities as T1 "
           "inner join Strategies as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void StrategyYieldCollectionPropertyBuilder::AssignProperty(Strategy * strategy, Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    strategy->SetYieldCollection(std::move(yieldCollection));
}

// Linux XP2 RVA 0x2218c00
void Strategy::SetVictoryType(const char * victoryType) {
    if (victoryType) m_VictoryType = victoryType;
    else m_VictoryType.Clear();
}

// Linux XP2 RVA 0x231e740
const char * Strategy::GetTypeName() const {
    return m_StrategyType.c_str();
}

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

// Linux XP2 RVA 0x2211c00
void ResolveReferences_StrategyConditionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::StrategyConditionCollection & targets) {
    StrategyConditionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c10
void ResolveReferences_StrategyPriorityCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::Strategy_PriorityCollection & targets) {
    StrategyPriorityCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c20
void ResolveReferences_StrategyVictoryReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::VictoryCollection & targets) {
    StrategyVictoryReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c30
void ResolveReferences_StrategyYieldCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::Strategy_YieldPriorityCollection & targets) {
    StrategyYieldCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/Strategy.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218bc0
void Strategy::SetStrategyType(const char * strategyType) {
    if (strategyType) {
        m_StrategyType = strategyType;
        m_StrategyTypeHash = GameCore::Utilities::MakeHash(strategyType);
    } else {
        m_StrategyType.Empty();
        m_StrategyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2218d50
const char * StrategyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Strategies";
}

// Linux XP2 RVA 0x2218d60
const char * StrategyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumConditionsNeeded, StrategyType, VictoryType FROM Strategies ORDER BY rowid";
}

} // namespace GameCore::Definition
