#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticStartStateDiplomaticStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c0f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c120
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::DiplomaticState * diplomaticStateReference);
};

inline const char * DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStartStates as T2 on T2.DiplomaticStateType = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetDiplomaticStateReference(value);
}

class DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c140
    static const char * GetPropertySql();
    // XP2 declaration 0x228c1a0
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};

inline const char * DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticStartStates as T2 on T2.OpponentCivLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetOpponentCivLevelReference(value);
}

class DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c1c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c1d0
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * playerCivLevelReference);
};

inline const char * DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticStartStates as T2 on T2.PlayerCivLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetPlayerCivLevelReference(value);
}

// Linux XP2 RVA 0x21f3310
GameCore::Definition::DiplomaticStartState * DiplomaticStartStateCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222c650
    auto* row = new DiplomaticStartState();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiplomaticStateType(query->GetText(1));
    row->SetOpponentCivLevel(query->GetText(2));
    row->SetPlayerCivLevel(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f33f0
void ResolveReferences_DiplomaticStartStateDiplomaticStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3400
void ResolveReferences_DiplomaticStartStateOpponentCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3410
void ResolveReferences_DiplomaticStartStatePlayerCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f32b0
void DiplomaticStartState::SetDiplomaticStateType(const char * diplomaticStateType) {
    if (diplomaticStateType) {
        m_DiplomaticStateType = diplomaticStateType;
    } else {
        m_DiplomaticStateType.Empty();
    }
}

// Linux XP2 RVA 0x21f32d0
void DiplomaticStartState::SetOpponentCivLevel(const char * opponentCivLevel) {
    if (opponentCivLevel) {
        m_OpponentCivLevel = opponentCivLevel;
    } else {
        m_OpponentCivLevel.Empty();
    }
}

// Linux XP2 RVA 0x21f32f0
void DiplomaticStartState::SetPlayerCivLevel(const char * playerCivLevel) {
    if (playerCivLevel) {
        m_PlayerCivLevel = playerCivLevel;
    } else {
        m_PlayerCivLevel.Empty();
    }
}

// Linux XP2 RVA 0x21f33d0
const char * DiplomaticStartStateCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStartStates";
}

// Linux XP2 RVA 0x21f33e0
const char * DiplomaticStartStateCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiplomaticStateType, OpponentCivLevel, PlayerCivLevel FROM DiplomaticStartStates ORDER"
           " BY rowid";
}

} // namespace GameCore::Definition
