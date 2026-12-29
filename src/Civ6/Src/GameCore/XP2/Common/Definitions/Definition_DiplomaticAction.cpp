#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bbd0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc00
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorObsoleteCivicReference);
};

inline const char * DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join DiplomaticActions as T2 on T2.InitiatorObsoleteCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * row, const GameCore::Definition::Civic * value) {
    row->SetInitiatorObsoleteCivicReference(value);
}

class DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bc20
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc30
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorPrereqCivicReference);
};

inline const char * DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join DiplomaticActions as T2 on T2.InitiatorPrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * row, const GameCore::Definition::Civic * value) {
    row->SetInitiatorPrereqCivicReference(value);
}

class DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bc50
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc60
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * initiatorPrereqTechReference);
};

inline const char * DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join DiplomaticActions as T2 on T2.InitiatorPrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * row, const GameCore::Definition::Technology * value) {
    row->SetInitiatorPrereqTechReference(value);
}

class DiplomaticActionTargetPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bc80
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc90
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * targetPrereqCivicReference);
};

inline const char * DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join DiplomaticActions as T2 on T2.TargetPrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * row, const GameCore::Definition::Civic * value) {
    row->SetTargetPrereqCivicReference(value);
}

class DiplomaticActionTargetPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bcc0
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * targetPrereqTechReference);
};

inline const char * DiplomaticActionTargetPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join DiplomaticActions as T2 on T2.TargetPrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticActionTargetPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * row, const GameCore::Definition::Technology * value) {
    row->SetTargetPrereqTechReference(value);
}

class DiplomaticActionValidStatesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> > {
public:
    // XP2 declaration 0x228bce0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bd70
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, GameCore::Definition::DiplomaticStateReferenceCollection && validStates);
};

inline const char * DiplomaticActionValidStatesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateActions as T2 on T2.StateType = T1.StateType "
           "inner join DiplomaticActions as T3 on T3.DiplomaticActionType = T2.DiplomaticActionType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DiplomaticActionValidStatesPropertyBuilder::AssignProperty(DiplomaticAction * diplomaticAction, DiplomaticStateReferenceCollection && validStates) {
    diplomaticAction->SetValidStates(std::move(validStates));
}

// Linux XP2 RVA 0x21f23a0
void DiplomaticAction::SetCivilopediaKey(const char * civilopediaKey) {
    if (civilopediaKey) m_CivilopediaKey = civilopediaKey;
    else m_CivilopediaKey.Clear();
}

// Linux XP2 RVA 0x21f2400
void DiplomaticAction::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f24a0
void DiplomaticAction::SetInitiatorObsoleteCivic(const char * initiatorObsoleteCivic) {
    if (initiatorObsoleteCivic) m_InitiatorObsoleteCivic = initiatorObsoleteCivic;
    else m_InitiatorObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x21f2500
void DiplomaticAction::SetInitiatorPrereqCivic(const char * initiatorPrereqCivic) {
    if (initiatorPrereqCivic) m_InitiatorPrereqCivic = initiatorPrereqCivic;
    else m_InitiatorPrereqCivic.Clear();
}

// Linux XP2 RVA 0x21f2560
void DiplomaticAction::SetInitiatorPrereqTech(const char * initiatorPrereqTech) {
    if (initiatorPrereqTech) m_InitiatorPrereqTech = initiatorPrereqTech;
    else m_InitiatorPrereqTech.Clear();
}

// Linux XP2 RVA 0x21f25c0
void DiplomaticAction::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x21f2630
void DiplomaticAction::SetTargetPrereqCivic(const char * targetPrereqCivic) {
    if (targetPrereqCivic) m_TargetPrereqCivic = targetPrereqCivic;
    else m_TargetPrereqCivic.Clear();
}

// Linux XP2 RVA 0x21f26a0
void DiplomaticAction::SetTargetPrereqTech(const char * targetPrereqTech) {
    if (targetPrereqTech) m_TargetPrereqTech = targetPrereqTech;
    else m_TargetPrereqTech.Clear();
}

// Linux XP2 RVA 0x21f2710
void DiplomaticAction::SetUIGroup(const char * uIGroup) {
    if (uIGroup) m_UIGroup = uIGroup;
    else m_UIGroup.Clear();
}

// Linux XP2 RVA 0x21f2780
GameCore::Definition::DiplomaticAction * DiplomaticActionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b850
    auto* row = new DiplomaticAction();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAgreement(query->GetBool(1));
    row->SetCaptureWarmongerPercent(query->GetInt(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCivilopediaKey(nullptr);
    } else {
        row->SetCivilopediaKey(query->GetText(3));
    }
    row->SetCost(query->GetInt(4));
    row->SetDenouncementTurnsRequired(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(6));
    }
    row->SetDiplomaticActionType(query->GetText(7));
    row->SetDuration(query->GetInt(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInitiatorObsoleteCivic(nullptr);
    } else {
        row->SetInitiatorObsoleteCivic(query->GetText(9));
    }
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInitiatorPrereqCivic(nullptr);
    } else {
        row->SetInitiatorPrereqCivic(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInitiatorPrereqTech(nullptr);
    } else {
        row->SetInitiatorPrereqTech(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(12));
    }
    row->SetIsNoCurrentDefensivePact(query->GetBool(13));
    row->SetIsNoCurrentDelegation(query->GetBool(14));
    row->SetIsNoCurrentDenunciation(query->GetBool(15));
    row->SetIsNoCurrentDOF(query->GetBool(16));
    row->SetIsNoCurrentEmbassy(query->GetBool(17));
    row->SetIsNoCurrentOpenBorders(query->GetBool(18));
    row->SetIsNoCurrentResearchAgreement(query->GetBool(19));
    row->SetRazeWarmongerPercent(query->GetInt(20));
    row->SetIsRequiresAdjacentEmpires(query->GetBool(21));
    row->SetIsRequiresAlliance(query->GetBool(22));
    row->SetIsRequiresArchaeologyIntrusion(query->GetBool(23));
    row->SetIsRequiresCapitalPath(query->GetBool(24));
    row->SetIsRequiresConvertedCity(query->GetBool(25));
    row->SetIsRequiresEspionageIntrusion(query->GetBool(26));
    row->SetRequiresLeadXEras(query->GetInt(27));
    row->SetIsRequiresOccupiedCity(query->GetBool(28));
    row->SetIsRequiresOccupiedFriendlyCity(query->GetBool(29));
    row->SetIsRequiresTeamMembership(query->GetBool(30));
    row->SetIsRequiresWarOnAlliedCityState(query->GetBool(31));
    if (query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetPrereqCivic(nullptr);
    } else {
        row->SetTargetPrereqCivic(query->GetText(32));
    }
    if (query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetPrereqTech(nullptr);
    } else {
        row->SetTargetPrereqTech(query->GetText(33));
    }
    if (query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUIGroup(nullptr);
    } else {
        row->SetUIGroup(query->GetText(34));
    }
    row->SetWarmongerPercent(query->GetInt(35));
    return row;
}

// Linux XP2 RVA 0x21f2ce0
void ResolveReferences_DiplomaticActionInitiatorObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2cf0
void ResolveReferences_DiplomaticActionInitiatorPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2d00
void ResolveReferences_DiplomaticActionInitiatorPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2d10
void ResolveReferences_DiplomaticActionTargetPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2d20
void ResolveReferences_DiplomaticActionTargetPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DiplomaticActionTargetPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2d30
void ResolveReferences_DiplomaticActionValidStates(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticActionValidStatesPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2460
void DiplomaticAction::SetDiplomaticActionType(const char * diplomaticActionType) {
    if (diplomaticActionType) {
        m_DiplomaticActionType = diplomaticActionType;
        m_DiplomaticActionTypeHash = GameCore::Utilities::MakeHash(diplomaticActionType);
    } else {
        m_DiplomaticActionType.Empty();
        m_DiplomaticActionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f2cc0
const char * DiplomaticActionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticActions";
}

// Linux XP2 RVA 0x21f2cd0
const char * DiplomaticActionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Agreement, CaptureWarmongerPercent, CivilopediaKey, Cost, DenouncementTurnsRequired, "
           "Description, DiplomaticActionType, Duration, InitiatorObsoleteCivic, InitiatorPrereqCivic, "
           "InitiatorPrereqTech, Name, NoCurrentDefensivePact, NoCurrentDelegation, NoCurrentDenunciation, "
           "NoCurrentDOF, NoCurrentEmbassy, NoCurrentOpenBorders, NoCurrentResearchAgreement, "
           "RazeWarmongerPercent, RequiresAdjacentEmpires, RequiresAlliance, RequiresArchaeologyIntrusion, "
           "RequiresCapitalPath, RequiresConvertedCity, RequiresEspionageIntrusion, RequiresLeadXEras, "
           "RequiresOccupiedCity, RequiresOccupiedFriendlyCity, RequiresTeamMembership, "
           "RequiresWarOnAlliedCityState, TargetPrereqCivic, TargetPrereqTech, UIGroup, WarmongerPercent FROM "
           "DiplomaticActions ORDER BY rowid";
}

} // namespace GameCore::Definition
