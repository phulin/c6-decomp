#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticStateTransitionActionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction> > {
public:
    // XP2 declaration 0x228c1f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c2a0
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection);
};

inline const char * DiplomaticStateTransitionActionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStateActions as T1 "
           "inner join DiplomaticStates as T2 on T2.StateType = T1.TransitionToState "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DiplomaticStateTransitionActionCollectionPropertyBuilder::AssignProperty(DiplomaticState * diplomaticState, DiplomaticStateActionReferenceCollection && transitionActionCollection) {
    diplomaticState->SetTransitionActionCollection(std::move(transitionActionCollection));
}

class DiplomaticStateTransitionsOutPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition> > {
public:
    // XP2 declaration 0x228c590
    static const char * GetPropertySql();
    // XP2 declaration 0x228c620
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut);
};

inline const char * DiplomaticStateTransitionsOutPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStateTransitions as T1 "
           "inner join DiplomaticStates as T2 on T2.StateType = T1.BaseState "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DiplomaticStateTransitionsOutPropertyBuilder::AssignProperty(DiplomaticState * diplomaticState, DiplomaticStateTransitionReferenceCollection && transitionsOut) {
    diplomaticState->SetTransitionsOut(std::move(transitionsOut));
}

class DiplomaticStateValidActionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction> > {
public:
    // XP2 declaration 0x228c910
    static const char * GetPropertySql();
    // XP2 declaration 0x228c920
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
};

inline const char * DiplomaticStateValidActionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStateActions as T1 "
           "inner join DiplomaticStates as T2 on T2.StateType = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DiplomaticStateValidActionsPropertyBuilder::AssignProperty(DiplomaticState * diplomaticState, DiplomaticStateActionReferenceCollection && validActions) {
    diplomaticState->SetValidActions(std::move(validActions));
}

// Linux XP2 RVA 0x21f3480
GameCore::Definition::DiplomaticState * DiplomaticStateCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222c9e0
    auto* row = new DiplomaticState();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiplomaticYieldBonus(query->GetInt(1));
    row->SetName(query->GetText(2));
    row->SetRelationshipLevel(query->GetInt(3));
    row->SetStateType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21f3590
void ResolveReferences_DiplomaticStateTransitionActionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & rows, const GameCore::Definition::DiplomaticStateActionCollection & targets) {
    DiplomaticStateTransitionActionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f35a0
void ResolveReferences_DiplomaticStateTransitionsOut(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & rows, const GameCore::Definition::DiplomaticStateTransitionCollection & targets) {
    DiplomaticStateTransitionsOutPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f35b0
void ResolveReferences_DiplomaticStateValidActions(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & rows, const GameCore::Definition::DiplomaticStateActionCollection & targets) {
    DiplomaticStateValidActionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3420
void DiplomaticState::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21f3440
void DiplomaticState::SetStateType(const char * stateType) {
    if (stateType) {
        m_StateType = stateType;
        m_StateTypeHash = GameCore::Utilities::MakeHash(stateType);
    } else {
        m_StateType.Empty();
        m_StateTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f3570
const char * DiplomaticStateCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStates";
}

// Linux XP2 RVA 0x21f3580
const char * DiplomaticStateCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiplomaticYieldBonus, Name, RelationshipLevel, StateType FROM DiplomaticStates ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition
