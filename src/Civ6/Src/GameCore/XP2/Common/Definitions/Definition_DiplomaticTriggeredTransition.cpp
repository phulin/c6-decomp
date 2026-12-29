#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.parts/DiplomaticTriggeredTransition.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228caa0
    static const char * GetPropertySql();
    // XP2 declaration 0x228cae0
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevel * civLevelReference);
};

inline const char * DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticTriggeredTransitions as T2 on T2.CivilizationLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetCivLevelReference(value);
}

class DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cb00
    static const char * GetPropertySql();
    // XP2 declaration 0x228cb10
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};

inline const char * DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticTriggeredTransitions as T2 on T2.OpponentCivilizationLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetOpponentCivLevelReference(value);
}

class DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cb30
    static const char * GetPropertySql();
    // XP2 declaration 0x228cb40
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

inline const char * DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticTriggeredTransitions as T2 on T2.TransitionState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetTransitionStateReference(value);
}

class DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cb60
    static const char * GetPropertySql();
    // XP2 declaration 0x228cbc0
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticTrigger * triggerReference);
};

inline const char * DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticTriggers as T1 "
           "inner join DiplomaticTriggeredTransitions as T2 on T2.TriggerType = T1.TriggerType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * row, const GameCore::Definition::DiplomaticTrigger * value) {
    row->SetTriggerReference(value);
}

// Linux XP2 RVA 0x21f3d70
GameCore::Definition::DiplomaticTriggeredTransition * DiplomaticTriggeredTransitionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222d580
    auto* row = new DiplomaticTriggeredTransition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationLevel(query->GetText(1));
    row->SetOpponentCivilizationLevel(query->GetText(2));
    row->SetTransitionState(query->GetText(3));
    row->SetTriggerType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21f3e70
void ResolveReferences_DiplomaticTriggeredTransitionCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3e80
void ResolveReferences_DiplomaticTriggeredTransitionOpponentCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3e90
void ResolveReferences_DiplomaticTriggeredTransitionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3ea0
void ResolveReferences_DiplomaticTriggeredTransitionTriggerReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::DiplomaticTriggerCollection & targets) {
    DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3cf0
void DiplomaticTriggeredTransition::SetCivilizationLevel(const char * civilizationLevel) {
    if (civilizationLevel) {
        m_CivilizationLevel = civilizationLevel;
    } else {
        m_CivilizationLevel.Empty();
    }
}

// Linux XP2 RVA 0x21f3d10
void DiplomaticTriggeredTransition::SetOpponentCivilizationLevel(const char * opponentCivilizationLevel) {
    if (opponentCivilizationLevel) {
        m_OpponentCivilizationLevel = opponentCivilizationLevel;
    } else {
        m_OpponentCivilizationLevel.Empty();
    }
}

// Linux XP2 RVA 0x21f3d30
void DiplomaticTriggeredTransition::SetTransitionState(const char * transitionState) {
    if (transitionState) {
        m_TransitionState = transitionState;
    } else {
        m_TransitionState.Empty();
    }
}

// Linux XP2 RVA 0x21f3d50
void DiplomaticTriggeredTransition::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
    } else {
        m_TriggerType.Empty();
    }
}

// Linux XP2 RVA 0x21f3e50
const char * DiplomaticTriggeredTransitionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticTriggeredTransitions";
}

// Linux XP2 RVA 0x21f3e60
const char * DiplomaticTriggeredTransitionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationLevel, OpponentCivilizationLevel, TransitionState, TriggerType FROM "
           "DiplomaticTriggeredTransitions ORDER BY rowid";
}

} // namespace GameCore::Definition
