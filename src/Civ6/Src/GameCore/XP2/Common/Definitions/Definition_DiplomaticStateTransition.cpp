#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticStateTransitionBaseStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c9c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c9f0
    static void AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * baseStateReference);
};

inline const char * DiplomaticStateTransitionBaseStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateTransitions as T2 on T2.BaseState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticStateTransitionBaseStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateTransition * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetBaseStateReference(value);
}

class DiplomaticStateTransitionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ca10
    static const char * GetPropertySql();
    // XP2 declaration 0x228ca20
    static void AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

inline const char * DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateTransitions as T2 on T2.TransitionState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateTransition * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetTransitionStateReference(value);
}

// Linux XP2 RVA 0x21f37b0
void DiplomaticStateTransition::SetAllowTransitionCheck(const char * allowTransitionCheck) {
    if (allowTransitionCheck) {
        m_AllowTransitionCheck = allowTransitionCheck;
        m_AllowTransitionCheckHash = GameCore::Utilities::MakeHash(allowTransitionCheck);
    } else {
        m_AllowTransitionCheck.Clear();
        m_AllowTransitionCheckHash = 0;
    }
}

// Linux XP2 RVA 0x21f3850
void DiplomaticStateTransition::SetOnTransitionAction(const char * onTransitionAction) {
    if (onTransitionAction) {
        m_OnTransitionAction = onTransitionAction;
        m_OnTransitionActionHash = GameCore::Utilities::MakeHash(onTransitionAction);
    } else {
        m_OnTransitionAction.Clear();
        m_OnTransitionActionHash = 0;
    }
}

// Linux XP2 RVA 0x21f38f0
DiplomaticStateTransition * DiplomaticStateTransitionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222d0d0
    auto* row = new DiplomaticStateTransition();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllowTransitionCheck(nullptr);
    } else {
        row->SetAllowTransitionCheck(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllowTransitionMax(Optional<int>(nullptr));
    } else {
        row->SetAllowTransitionMax(Optional<int>(query->GetInt(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllowTransitionMin(Optional<int>(nullptr));
    } else {
        row->SetAllowTransitionMin(Optional<int>(query->GetInt(3)));
    }
    row->SetBaseState(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOnTransitionAction(nullptr);
    } else {
        row->SetOnTransitionAction(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequireTransitionMax(Optional<int>(nullptr));
    } else {
        row->SetRequireTransitionMax(Optional<int>(query->GetInt(6)));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequireTransitionMin(Optional<int>(nullptr));
    } else {
        row->SetRequireTransitionMin(Optional<int>(query->GetInt(7)));
    }
    row->SetThrottleTurns(query->GetInt(8));
    row->SetTransitionState(query->GetText(9));
    return row;
}

// Linux XP2 RVA 0x21f3be0
void ResolveReferences_DiplomaticStateTransitionBaseStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateTransitionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStateTransitionBaseStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3bf0
void ResolveReferences_DiplomaticStateTransitionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateTransitionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3830
void DiplomaticStateTransition::SetBaseState(const char * baseState) {
    if (baseState) {
        m_BaseState = baseState;
    } else {
        m_BaseState.Empty();
    }
}

// Linux XP2 RVA 0x21f38d0
void DiplomaticStateTransition::SetTransitionState(const char * transitionState) {
    if (transitionState) {
        m_TransitionState = transitionState;
    } else {
        m_TransitionState.Empty();
    }
}

// Linux XP2 RVA 0x21f3bc0
const char * DiplomaticStateTransitionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStateTransitions";
}

// Linux XP2 RVA 0x21f3bd0
const char * DiplomaticStateTransitionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowTransitionCheck, AllowTransitionMax, AllowTransitionMin, BaseState, "
           "OnTransitionAction, RequireTransitionMax, RequireTransitionMin, ThrottleTurns, TransitionState FROM "
           "DiplomaticStateTransitions ORDER BY rowid";
}

} // namespace GameCore::Definition
