#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6ea0
void EmergencyScoreSource::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f6f40
void EmergencyScoreSource::SetFromBuilding(const char * fromBuilding) {
    if (fromBuilding) {
        m_FromBuilding = fromBuilding;
        m_FromBuildingHash = GameCore::Utilities::MakeHash(fromBuilding);
    } else {
        m_FromBuilding.Clear();
        m_FromBuildingHash = 0;
    }
}

// Linux XP2 RVA 0x21f6fc0
void EmergencyScoreSource::SetFromDistrict(const char * fromDistrict) {
    if (fromDistrict) {
        m_FromDistrict = fromDistrict;
        m_FromDistrictHash = GameCore::Utilities::MakeHash(fromDistrict);
    } else {
        m_FromDistrict.Clear();
        m_FromDistrictHash = 0;
    }
}

// Linux XP2 RVA 0x21f7040
void EmergencyScoreSource::SetFromGreatPerson(const char * fromGreatPerson) {
    if (fromGreatPerson) {
        m_FromGreatPerson = fromGreatPerson;
        m_FromGreatPersonHash = GameCore::Utilities::MakeHash(fromGreatPerson);
    } else {
        m_FromGreatPerson.Clear();
        m_FromGreatPersonHash = 0;
    }
}

// Linux XP2 RVA 0x21f70c0
void EmergencyScoreSource::SetFromProject(const char * fromProject) {
    if (fromProject) {
        m_FromProject = fromProject;
        m_FromProjectHash = GameCore::Utilities::MakeHash(fromProject);
    } else {
        m_FromProject.Clear();
        m_FromProjectHash = 0;
    }
}

// Linux XP2 RVA 0x21f7140
void EmergencyScoreSource::SetScoreSourceType(const char * scoreSourceType) {
    if (scoreSourceType) {
        m_ScoreSourceType = scoreSourceType;
        m_ScoreSourceTypeHash = GameCore::Utilities::MakeHash(scoreSourceType);
    } else {
        m_ScoreSourceType.Clear();
        m_ScoreSourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231bd10
const char * EmergencyScoreSource::GetTypeName() const {
    return m_ScoreSourceType ? m_ScoreSourceType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21f71c0
GameCore::Definition::EmergencyScoreSource * EmergencyScoreSourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231cf0
    auto* row = new EmergencyScoreSource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAttackedEnemyCity(query->GetBool(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(2));
    }
    row->SetEmergencyType(query->GetText(3));
    row->SetIsFromAtWar(query->GetBool(4));
    row->SetIsFromBadCO2Footprint(query->GetBool(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetFromBuilding(nullptr);
    } else {
        row->SetFromBuilding(query->GetText(6));
    }
    row->SetIsFromCO2Footprint(query->GetBool(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetFromDistrict(nullptr);
    } else {
        row->SetFromDistrict(query->GetText(8));
    }
    row->SetIsFromFavor(query->GetBool(9));
    row->SetIsFromGold(query->GetBool(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetFromGreatPerson(nullptr);
    } else {
        row->SetFromGreatPerson(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetFromProject(nullptr);
    } else {
        row->SetFromProject(query->GetText(12));
    }
    row->SetIsFromSacrificedUnitStrength(query->GetBool(13));
    row->SetIsKilledEnemyUnit(query->GetBool(14));
    row->SetIsMilitaryInEnemyTerritory(query->GetBool(15));
    row->SetIsReligionAttackedEnemy(query->GetBool(16));
    row->SetIsReligiousInEnemyTerritory(query->GetBool(17));
    row->SetIsReligiousUnitsInEnemyTerritory(query->GetBool(18));
    row->SetScoreAmount(query->GetInt(19));
    if (query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetScoreSourceType(nullptr);
    } else {
        row->SetScoreSourceType(query->GetText(20));
    }
    row->SetIsSpreadReligion(query->GetBool(21));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.parts/EmergencyScoreSource.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6f00
void EmergencyScoreSource::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f7550
const char * EmergencyScoreSourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyScoreSources";
}

// Linux XP2 RVA 0x21f7560
const char * EmergencyScoreSourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackedEnemyCity, Description, EmergencyType, FromAtWar, FromBadCO2Footprint, "
           "FromBuilding, FromCO2Footprint, FromDistrict, FromFavor, FromGold, FromGreatPerson, FromProject, "
           "FromSacrificedUnitStrength, KilledEnemyUnit, MilitaryInEnemyTerritory, ReligionAttackedEnemy, "
           "ReligiousInEnemyTerritory, ReligiousUnitsInEnemyTerritory, ScoreAmount, ScoreSourceType, "
           "SpreadReligion FROM EmergencyScoreSources ORDER BY rowid";
}

} // namespace GameCore::Definition
