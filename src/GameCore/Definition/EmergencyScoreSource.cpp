#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyScoreSource.cpp.h"





































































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

















} // namespace GameCore::Definition
