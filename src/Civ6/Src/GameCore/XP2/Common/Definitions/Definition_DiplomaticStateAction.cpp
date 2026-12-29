#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticStateActionDiplomaticActionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c940
    static const char * GetPropertySql();
    // XP2 declaration 0x228c970
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticAction * diplomaticActionReference);
};

inline const char * DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticActions as T1 "
           "inner join DiplomaticStateActions as T2 on T2.DiplomaticActionType = T1.DiplomaticActionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction * row, const GameCore::Definition::DiplomaticAction * value) {
    row->SetDiplomaticActionReference(value);
}

class DiplomaticStateActionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c990
    static const char * GetPropertySql();
    // XP2 declaration 0x228c9a0
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

inline const char * DiplomaticStateActionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateActions as T2 on T2.TransitionToState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticStateActionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetTransitionStateReference(value);
}

// Linux XP2 RVA 0x21f35c0
void DiplomaticStateAction::SetTransitionToState(const char * transitionToState) {
    if (transitionToState) m_TransitionToState = transitionToState;
    else m_TransitionToState.Clear();
}

// Linux XP2 RVA 0x21f3620
GameCore::Definition::DiplomaticStateAction * DiplomaticStateActionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222ce20
    auto* row = new DiplomaticStateAction();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAiAllowed(query->GetBool(1));
    row->SetCost(query->GetInt(2));
    row->SetDiplomaticActionType(query->GetInt(3));
    row->SetStateType(query->GetInt(4));
    row->SetIsTeamOnly(query->GetBool(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTransitionToState(nullptr);
    } else {
        row->SetTransitionToState(query->GetText(6));
    }
    row->SetWorth(query->GetInt(7));
    return row;
}

// Linux XP2 RVA 0x21f3790
void ResolveReferences_DiplomaticStateActionDiplomaticActionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateActionCollection & rows, const GameCore::Definition::DiplomaticActionCollection & targets) {
    DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f37a0
void ResolveReferences_DiplomaticStateActionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateActionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStateActionTransitionStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3770
const char * DiplomaticStateActionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStateActions";
}

// Linux XP2 RVA 0x21f3780
const char * DiplomaticStateActionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiAllowed, Cost, DiplomaticActionType, StateType, TeamOnly, TransitionToState, Worth "
           "FROM DiplomaticStateActions ORDER BY rowid";
}

} // namespace GameCore::Definition
