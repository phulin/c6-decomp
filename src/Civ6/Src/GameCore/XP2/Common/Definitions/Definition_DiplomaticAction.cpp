#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticAction.cpp.h"

namespace GameCore::Definition {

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

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DiplomaticActionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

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

} // namespace GameCore::Definition
