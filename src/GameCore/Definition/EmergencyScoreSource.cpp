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

// Linux XP2 RVA 0x21f6f00
void EmergencyScoreSource::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) m_EmergencyType = emergencyType;
    else m_EmergencyType.Empty();
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f6f40
void EmergencyScoreSource::SetFromBuilding(const char * fromBuilding) {
    if (fromBuilding) m_FromBuilding = fromBuilding;
    else m_FromBuilding.Clear();
    m_FromBuildingHash = fromBuilding ? GameCore::Utilities::MakeHash(fromBuilding) : 0;
}

// Linux XP2 RVA 0x21f6fc0
void EmergencyScoreSource::SetFromDistrict(const char * fromDistrict) {
    if (fromDistrict) m_FromDistrict = fromDistrict;
    else m_FromDistrict.Clear();
    m_FromDistrictHash = fromDistrict ? GameCore::Utilities::MakeHash(fromDistrict) : 0;
}

// Linux XP2 RVA 0x21f7040
void EmergencyScoreSource::SetFromGreatPerson(const char * fromGreatPerson) {
    if (fromGreatPerson) m_FromGreatPerson = fromGreatPerson;
    else m_FromGreatPerson.Clear();
    m_FromGreatPersonHash = fromGreatPerson ? GameCore::Utilities::MakeHash(fromGreatPerson) : 0;
}

// Linux XP2 RVA 0x21f70c0
void EmergencyScoreSource::SetFromProject(const char * fromProject) {
    if (fromProject) m_FromProject = fromProject;
    else m_FromProject.Clear();
    m_FromProjectHash = fromProject ? GameCore::Utilities::MakeHash(fromProject) : 0;
}

// Linux XP2 RVA 0x21f7140
void EmergencyScoreSource::SetScoreSourceType(const char * scoreSourceType) {
    if (scoreSourceType) m_ScoreSourceType = scoreSourceType;
    else m_ScoreSourceType.Clear();
    m_ScoreSourceTypeHash = scoreSourceType ? GameCore::Utilities::MakeHash(scoreSourceType) : 0;
}



// Linux XP2 RVA 0x231bd10
const char * EmergencyScoreSource::GetTypeName() const {
    return m_ScoreSourceType ? m_ScoreSourceType.Get().c_str() : nullptr;
}

















} // namespace GameCore::Definition
