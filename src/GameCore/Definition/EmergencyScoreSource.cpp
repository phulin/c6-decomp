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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2290910
    [[nodiscard]] std::int32_t EmergencyScoreSource::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2231df0
    void EmergencyScoreSource::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c7430
    void EmergencyScoreSource::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22c7960
    [[nodiscard]] std::uint32_t EmergencyScoreSource::GetTypeHash() const { return m_ScoreSourceTypeHash; }

    // Linux XP2 RVA 0x2231e00
    void EmergencyScoreSource::SetIsAttackedEnemyCity(bool attackedEnemyCity) { m_AttackedEnemyCity = attackedEnemyCity; }

    // Linux XP2 RVA 0x2231e20
    void EmergencyScoreSource::SetIsFromAtWar(bool fromAtWar) { m_FromAtWar = fromAtWar; }

    // Linux XP2 RVA 0x2231e40
    void EmergencyScoreSource::SetIsFromBadCO2Footprint(bool fromBadCO2Footprint) { m_FromBadCO2Footprint = fromBadCO2Footprint; }

    // Linux XP2 RVA 0x2231e60
    void EmergencyScoreSource::SetIsFromCO2Footprint(bool fromCO2Footprint) { m_FromCO2Footprint = fromCO2Footprint; }

    // Linux XP2 RVA 0x2231e80
    void EmergencyScoreSource::SetIsFromFavor(bool fromFavor) { m_FromFavor = fromFavor; }

    // Linux XP2 RVA 0x2231ea0
    void EmergencyScoreSource::SetIsFromGold(bool fromGold) { m_FromGold = fromGold; }

    // Linux XP2 RVA 0x2231ec0
    void EmergencyScoreSource::SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength) { m_FromSacrificedUnitStrength = fromSacrificedUnitStrength; }

    // Linux XP2 RVA 0x2231ee0
    void EmergencyScoreSource::SetIsKilledEnemyUnit(bool killedEnemyUnit) { m_KilledEnemyUnit = killedEnemyUnit; }

    // Linux XP2 RVA 0x2231f00
    void EmergencyScoreSource::SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory) { m_MilitaryInEnemyTerritory = militaryInEnemyTerritory; }

    // Linux XP2 RVA 0x2231f20
    void EmergencyScoreSource::SetIsReligionAttackedEnemy(bool religionAttackedEnemy) { m_ReligionAttackedEnemy = religionAttackedEnemy; }

    // Linux XP2 RVA 0x2231f40
    void EmergencyScoreSource::SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory) { m_ReligiousInEnemyTerritory = religiousInEnemyTerritory; }

    // Linux XP2 RVA 0x2231f60
    void EmergencyScoreSource::SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory) { m_ReligiousUnitsInEnemyTerritory = religiousUnitsInEnemyTerritory; }

    // Linux XP2 RVA 0x2231f80
    void EmergencyScoreSource::SetScoreAmount(std::int32_t scoreAmount) { m_ScoreAmount = scoreAmount; }

    // Linux XP2 RVA 0x2231f90
    void EmergencyScoreSource::SetIsSpreadReligion(bool spreadReligion) { m_SpreadReligion = spreadReligion; }

    // Linux XP2 RVA 0x29388c0
    [[nodiscard]] const char* EmergencyScoreSource::GetFromProject() const { return m_FromProject ? m_FromProject->c_str() : nullptr; }

    // Linux XP2 RVA 0x2938920
    [[nodiscard]] bool EmergencyScoreSource::IsAttackedEnemyCity() const { return m_AttackedEnemyCity; }

    // Linux XP2 RVA 0x29389d0
    [[nodiscard]] const char* EmergencyScoreSource::GetFromBuilding() const { return m_FromBuilding ? m_FromBuilding->c_str() : nullptr; }

    // Linux XP2 RVA 0x2938a00
    [[nodiscard]] const char* EmergencyScoreSource::GetFromDistrict() const { return m_FromDistrict ? m_FromDistrict->c_str() : nullptr; }

    // Linux XP2 RVA 0x2938960
    [[nodiscard]] const char* EmergencyScoreSource::GetFromGreatPerson() const { return m_FromGreatPerson ? m_FromGreatPerson->c_str() : nullptr; }

    // Linux XP2 RVA 0x2938a40
    [[nodiscard]] bool EmergencyScoreSource::IsFromAtWar() const { return m_FromAtWar; }

    // Linux XP2 RVA 0x2938a50
    [[nodiscard]] bool EmergencyScoreSource::IsFromBadCO2Footprint() const { return m_FromBadCO2Footprint; }

    // Linux XP2 RVA 0x2938950
    [[nodiscard]] bool EmergencyScoreSource::IsFromCO2Footprint() const { return m_FromCO2Footprint; }

    // Linux XP2 RVA 0x2938940
    [[nodiscard]] bool EmergencyScoreSource::IsFromFavor() const { return m_FromFavor; }

    // Linux XP2 RVA 0x206de10
    [[nodiscard]] bool EmergencyScoreSource::IsFromGold() const { return m_FromGold; }

    // Linux XP2 RVA 0x2938a60
    [[nodiscard]] bool EmergencyScoreSource::IsFromSacrificedUnitStrength() const { return m_FromSacrificedUnitStrength; }

    // Linux XP2 RVA 0x2938910
    [[nodiscard]] bool EmergencyScoreSource::IsKilledEnemyUnit() const { return m_KilledEnemyUnit; }

    // Linux XP2 RVA 0x29388f0
    [[nodiscard]] bool EmergencyScoreSource::IsMilitaryInEnemyTerritory() const { return m_MilitaryInEnemyTerritory; }

    // Linux XP2 RVA 0x2938930
    [[nodiscard]] bool EmergencyScoreSource::IsReligionAttackedEnemy() const { return m_ReligionAttackedEnemy; }

    // Linux XP2 RVA 0x2938a30
    [[nodiscard]] bool EmergencyScoreSource::IsReligiousInEnemyTerritory() const { return m_ReligiousInEnemyTerritory; }

    // Linux XP2 RVA 0x2938900
    [[nodiscard]] bool EmergencyScoreSource::IsReligiousUnitsInEnemyTerritory() const { return m_ReligiousUnitsInEnemyTerritory; }

    // Linux XP2 RVA 0x21d6100
    [[nodiscard]] std::uint32_t EmergencyScoreSource::GetEmergencyTypeHash() const { return m_EmergencyTypeHash; }

    // Linux XP2 RVA 0x29393d0
    [[nodiscard]] std::uint32_t EmergencyScoreSource::GetFromBuildingHash() const { return m_FromBuildingHash; }

    // Linux XP2 RVA 0x2939410
    [[nodiscard]] std::uint32_t EmergencyScoreSource::GetFromDistrictHash() const { return m_FromDistrictHash; }

    // Linux XP2 RVA 0x29393c0
    [[nodiscard]] std::uint32_t EmergencyScoreSource::GetFromGreatPersonHash() const { return m_FromGreatPersonHash; }

    // Linux XP2 RVA 0x2939310
    [[nodiscard]] std::uint32_t EmergencyScoreSource::GetFromProjectHash() const { return m_FromProjectHash; }

    // Linux XP2 RVA 0x2939320
    [[nodiscard]] std::int32_t EmergencyScoreSource::GetScoreAmount() const { return m_ScoreAmount; }

}
