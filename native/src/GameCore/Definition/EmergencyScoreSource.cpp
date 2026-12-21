#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x206de10
bool GameCore::Definition::EmergencyScoreSource::IsFromGold() const {
    return m_FromGold;
}

// Linux XP2 RVA 0x21d6100
uint32 GameCore::Definition::EmergencyScoreSource::GetEmergencyTypeHash() const {
    return m_EmergencyTypeHash;
}

// Linux XP2 RVA 0x2231df0
void GameCore::Definition::EmergencyScoreSource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2231e00
void GameCore::Definition::EmergencyScoreSource::SetIsAttackedEnemyCity(bool attackedEnemyCity) {
    this->m_AttackedEnemyCity = attackedEnemyCity;
}

// Linux XP2 RVA 0x2231e20
void GameCore::Definition::EmergencyScoreSource::SetIsFromAtWar(bool fromAtWar) {
    this->m_FromAtWar = fromAtWar;
}

// Linux XP2 RVA 0x2231e40
void GameCore::Definition::EmergencyScoreSource::SetIsFromBadCO2Footprint(bool fromBadCO2Footprint) {
    this->m_FromBadCO2Footprint = fromBadCO2Footprint;
}

// Linux XP2 RVA 0x2231e60
void GameCore::Definition::EmergencyScoreSource::SetIsFromCO2Footprint(bool fromCO2Footprint) {
    this->m_FromCO2Footprint = fromCO2Footprint;
}

// Linux XP2 RVA 0x2231e80
void GameCore::Definition::EmergencyScoreSource::SetIsFromFavor(bool fromFavor) {
    this->m_FromFavor = fromFavor;
}

// Linux XP2 RVA 0x2231ea0
void GameCore::Definition::EmergencyScoreSource::SetIsFromGold(bool fromGold) {
    this->m_FromGold = fromGold;
}

// Linux XP2 RVA 0x2231ec0
void GameCore::Definition::EmergencyScoreSource::SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength) {
    this->m_FromSacrificedUnitStrength = fromSacrificedUnitStrength;
}

// Linux XP2 RVA 0x2231ee0
void GameCore::Definition::EmergencyScoreSource::SetIsKilledEnemyUnit(bool killedEnemyUnit) {
    this->m_KilledEnemyUnit = killedEnemyUnit;
}

// Linux XP2 RVA 0x2231f00
void GameCore::Definition::EmergencyScoreSource::SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory) {
    this->m_MilitaryInEnemyTerritory = militaryInEnemyTerritory;
}

// Linux XP2 RVA 0x2231f20
void GameCore::Definition::EmergencyScoreSource::SetIsReligionAttackedEnemy(bool religionAttackedEnemy) {
    this->m_ReligionAttackedEnemy = religionAttackedEnemy;
}

// Linux XP2 RVA 0x2231f40
void GameCore::Definition::EmergencyScoreSource::SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory) {
    this->m_ReligiousInEnemyTerritory = religiousInEnemyTerritory;
}

// Linux XP2 RVA 0x2231f60
void GameCore::Definition::EmergencyScoreSource::SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory) {
    this->m_ReligiousUnitsInEnemyTerritory = religiousUnitsInEnemyTerritory;
}

// Linux XP2 RVA 0x2231f80
void GameCore::Definition::EmergencyScoreSource::SetScoreAmount(int32 scoreAmount) {
    this->m_ScoreAmount = scoreAmount;
}

// Linux XP2 RVA 0x2231f90
void GameCore::Definition::EmergencyScoreSource::SetIsSpreadReligion(bool spreadReligion) {
    this->m_SpreadReligion = spreadReligion;
}

// Linux XP2 RVA 0x2290910
int32 GameCore::Definition::EmergencyScoreSource::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c7430
void GameCore::Definition::EmergencyScoreSource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22c7960
uint32 GameCore::Definition::EmergencyScoreSource::GetTypeHash() const {
    return m_ScoreSourceTypeHash;
}

// Linux XP2 RVA 0x29388f0
bool GameCore::Definition::EmergencyScoreSource::IsMilitaryInEnemyTerritory() const {
    return m_MilitaryInEnemyTerritory;
}

// Linux XP2 RVA 0x2938900
bool GameCore::Definition::EmergencyScoreSource::IsReligiousUnitsInEnemyTerritory() const {
    return m_ReligiousUnitsInEnemyTerritory;
}

// Linux XP2 RVA 0x2938930
bool GameCore::Definition::EmergencyScoreSource::IsReligionAttackedEnemy() const {
    return m_ReligionAttackedEnemy;
}

// Linux XP2 RVA 0x2938940
bool GameCore::Definition::EmergencyScoreSource::IsFromFavor() const {
    return m_FromFavor;
}

// Linux XP2 RVA 0x2938950
bool GameCore::Definition::EmergencyScoreSource::IsFromCO2Footprint() const {
    return m_FromCO2Footprint;
}

// Linux XP2 RVA 0x2938a30
bool GameCore::Definition::EmergencyScoreSource::IsReligiousInEnemyTerritory() const {
    return m_ReligiousInEnemyTerritory;
}

// Linux XP2 RVA 0x2938a40
bool GameCore::Definition::EmergencyScoreSource::IsFromAtWar() const {
    return m_FromAtWar;
}

// Linux XP2 RVA 0x2938a50
bool GameCore::Definition::EmergencyScoreSource::IsFromBadCO2Footprint() const {
    return m_FromBadCO2Footprint;
}

// Linux XP2 RVA 0x2938a60
bool GameCore::Definition::EmergencyScoreSource::IsFromSacrificedUnitStrength() const {
    return m_FromSacrificedUnitStrength;
}

// Linux XP2 RVA 0x2939310
uint32 GameCore::Definition::EmergencyScoreSource::GetFromProjectHash() const {
    return m_FromProjectHash;
}

// Linux XP2 RVA 0x2939320
int32 GameCore::Definition::EmergencyScoreSource::GetScoreAmount() const {
    return m_ScoreAmount;
}

// Linux XP2 RVA 0x29393c0
uint32 GameCore::Definition::EmergencyScoreSource::GetFromGreatPersonHash() const {
    return m_FromGreatPersonHash;
}

// Linux XP2 RVA 0x29393d0
uint32 GameCore::Definition::EmergencyScoreSource::GetFromBuildingHash() const {
    return m_FromBuildingHash;
}

// Linux XP2 RVA 0x2939410
uint32 GameCore::Definition::EmergencyScoreSource::GetFromDistrictHash() const {
    return m_FromDistrictHash;
}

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

// Linux XP2 RVA 0x231bce0
void EmergencyScoreSource::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bd10
const char * EmergencyScoreSource::GetTypeName() const {
    return m_ScoreSourceType ? m_ScoreSourceType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272e9f0
const char * EmergencyScoreSource::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x29388c0
const char * EmergencyScoreSource::GetFromProject() const { return m_FromProject.IsValid() ? m_FromProject.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2938910
bool EmergencyScoreSource::IsKilledEnemyUnit() const { return m_KilledEnemyUnit; }

// Linux XP2 RVA 0x2938920
bool EmergencyScoreSource::IsAttackedEnemyCity() const { return m_AttackedEnemyCity; }

// Linux XP2 RVA 0x2938960
const char * EmergencyScoreSource::GetFromGreatPerson() const { return m_FromGreatPerson.IsValid() ? m_FromGreatPerson.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29389d0
const char * EmergencyScoreSource::GetFromBuilding() const { return m_FromBuilding.IsValid() ? m_FromBuilding.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2938a00
const char * EmergencyScoreSource::GetFromDistrict() const { return m_FromDistrict.IsValid() ? m_FromDistrict.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2231cf0
EmergencyScoreSource::EmergencyScoreSource() = default;

// Linux XP2 RVA 0x227b670
// Linux XP2 RVA 0x227b6d0
EmergencyScoreSource::~EmergencyScoreSource() = default;

} // namespace GameCore::Definition
