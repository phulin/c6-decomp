#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6ea0
void EmergencyScoreSource::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f6f00
void EmergencyScoreSource::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f6f40
void EmergencyScoreSource::SetFromBuilding(const char* fromBuilding) {
    if (fromBuilding) m_FromBuilding = fromBuilding;
    else m_FromBuilding.reset();
    m_FromBuildingHash = fromBuilding ? GameCore::Utilities::MakeHash(fromBuilding) : 0;
}

// Linux XP2 RVA 0x21f6fc0
void EmergencyScoreSource::SetFromDistrict(const char* fromDistrict) {
    if (fromDistrict) m_FromDistrict = fromDistrict;
    else m_FromDistrict.reset();
    m_FromDistrictHash = fromDistrict ? GameCore::Utilities::MakeHash(fromDistrict) : 0;
}

// Linux XP2 RVA 0x21f7040
void EmergencyScoreSource::SetFromGreatPerson(const char* fromGreatPerson) {
    if (fromGreatPerson) m_FromGreatPerson = fromGreatPerson;
    else m_FromGreatPerson.reset();
    m_FromGreatPersonHash = fromGreatPerson ? GameCore::Utilities::MakeHash(fromGreatPerson) : 0;
}

// Linux XP2 RVA 0x21f70c0
void EmergencyScoreSource::SetFromProject(const char* fromProject) {
    if (fromProject) m_FromProject = fromProject;
    else m_FromProject.reset();
    m_FromProjectHash = fromProject ? GameCore::Utilities::MakeHash(fromProject) : 0;
}

// Linux XP2 RVA 0x21f7140
void EmergencyScoreSource::SetScoreSourceType(const char* scoreSourceType) {
    if (scoreSourceType) m_ScoreSourceType = scoreSourceType;
    else m_ScoreSourceType.reset();
    m_ScoreSourceTypeHash = scoreSourceType ? GameCore::Utilities::MakeHash(scoreSourceType) : 0;
}

// Linux XP2 RVA 0x2231cf0
EmergencyScoreSource::EmergencyScoreSource() = default;

// Linux XP2 RVA 0x227b670
// Linux XP2 RVA 0x227b6d0
EmergencyScoreSource::~EmergencyScoreSource() = default;

// Linux XP2 RVA 0x231bce0
void EmergencyScoreSource::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bd10
const char* EmergencyScoreSource::GetTypeName() const {
    return m_ScoreSourceType ? m_ScoreSourceType->c_str() : nullptr;
}

// Linux XP2 RVA 0x272e9f0
const char* EmergencyScoreSource::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition
