#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline bool GameCore::Definition::EmergencyScoreSource::IsFromGold() const {
    return m_FromGold;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetEmergencyTypeHash() const {
    return m_EmergencyTypeHash;
}
inline void GameCore::Definition::EmergencyScoreSource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsAttackedEnemyCity(bool attackedEnemyCity) {
    this->m_AttackedEnemyCity = attackedEnemyCity;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromAtWar(bool fromAtWar) {
    this->m_FromAtWar = fromAtWar;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromBadCO2Footprint(bool fromBadCO2Footprint) {
    this->m_FromBadCO2Footprint = fromBadCO2Footprint;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromCO2Footprint(bool fromCO2Footprint) {
    this->m_FromCO2Footprint = fromCO2Footprint;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromFavor(bool fromFavor) {
    this->m_FromFavor = fromFavor;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromGold(bool fromGold) {
    this->m_FromGold = fromGold;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength) {
    this->m_FromSacrificedUnitStrength = fromSacrificedUnitStrength;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsKilledEnemyUnit(bool killedEnemyUnit) {
    this->m_KilledEnemyUnit = killedEnemyUnit;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory) {
    this->m_MilitaryInEnemyTerritory = militaryInEnemyTerritory;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsReligionAttackedEnemy(bool religionAttackedEnemy) {
    this->m_ReligionAttackedEnemy = religionAttackedEnemy;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory) {
    this->m_ReligiousInEnemyTerritory = religiousInEnemyTerritory;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory) {
    this->m_ReligiousUnitsInEnemyTerritory = religiousUnitsInEnemyTerritory;
}
inline void GameCore::Definition::EmergencyScoreSource::SetScoreAmount(int32 scoreAmount) {
    this->m_ScoreAmount = scoreAmount;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsSpreadReligion(bool spreadReligion) {
    this->m_SpreadReligion = spreadReligion;
}
inline int32 GameCore::Definition::EmergencyScoreSource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyScoreSource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetTypeHash() const {
    return m_ScoreSourceTypeHash;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsMilitaryInEnemyTerritory() const {
    return m_MilitaryInEnemyTerritory;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsReligiousUnitsInEnemyTerritory() const {
    return m_ReligiousUnitsInEnemyTerritory;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsReligionAttackedEnemy() const {
    return m_ReligionAttackedEnemy;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromFavor() const {
    return m_FromFavor;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromCO2Footprint() const {
    return m_FromCO2Footprint;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsReligiousInEnemyTerritory() const {
    return m_ReligiousInEnemyTerritory;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromAtWar() const {
    return m_FromAtWar;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromBadCO2Footprint() const {
    return m_FromBadCO2Footprint;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromSacrificedUnitStrength() const {
    return m_FromSacrificedUnitStrength;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetFromProjectHash() const {
    return m_FromProjectHash;
}
inline int32 GameCore::Definition::EmergencyScoreSource::GetScoreAmount() const {
    return m_ScoreAmount;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetFromGreatPersonHash() const {
    return m_FromGreatPersonHash;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetFromBuildingHash() const {
    return m_FromBuildingHash;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetFromDistrictHash() const {
    return m_FromDistrictHash;
}
namespace GameCore::Definition {
inline void EmergencyScoreSource::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyScoreSource::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetFromProject() const { return m_FromProject.IsValid() ? m_FromProject.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool EmergencyScoreSource::IsKilledEnemyUnit() const { return m_KilledEnemyUnit; }
}
namespace GameCore::Definition {
inline bool EmergencyScoreSource::IsAttackedEnemyCity() const { return m_AttackedEnemyCity; }
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetFromGreatPerson() const { return m_FromGreatPerson.IsValid() ? m_FromGreatPerson.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetFromBuilding() const { return m_FromBuilding.IsValid() ? m_FromBuilding.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetFromDistrict() const { return m_FromDistrict.IsValid() ? m_FromDistrict.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
