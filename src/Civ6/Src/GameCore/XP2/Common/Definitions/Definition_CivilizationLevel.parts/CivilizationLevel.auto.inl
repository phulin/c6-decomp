#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline bool GameCore::Definition::CivilizationLevel::IsCanBuildWonders() const {
    return m_CanBuildWonders;
}
inline uint32 GameCore::Definition::CivilizationLevel::GetTypeHash() const {
    return m_CivilizationLevelTypeHash;
}
inline uint32 GameCore::Definition::CivilizationLevel::GetCivilizationLevelTypeHash() const {
    return m_CivilizationLevelTypeHash;
}
inline void GameCore::Definition::CivilizationLevel::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture) {
    this->m_CanAnnexTilesWithCulture = canAnnexTilesWithCulture;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold) {
    this->m_CanAnnexTilesWithGold = canAnnexTilesWithGold;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence) {
    this->m_CanAnnexTilesWithReceivedInfluence = canAnnexTilesWithReceivedInfluence;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanBuildWonders(bool canBuildWonders) {
    this->m_CanBuildWonders = canBuildWonders;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanEarnGreatPeople(bool canEarnGreatPeople) {
    this->m_CanEarnGreatPeople = canEarnGreatPeople;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanFoundCities(bool canFoundCities) {
    this->m_CanFoundCities = canFoundCities;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanGiveInfluence(bool canGiveInfluence) {
    this->m_CanGiveInfluence = canGiveInfluence;
}
inline void GameCore::Definition::CivilizationLevel::SetIsCanReceiveInfluence(bool canReceiveInfluence) {
    this->m_CanReceiveInfluence = canReceiveInfluence;
}
inline void GameCore::Definition::CivilizationLevel::SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements) {
    this->m_IgnoresUnitStrategicResourceRequirements = ignoresUnitStrategicResourceRequirements;
}
inline void GameCore::Definition::CivilizationLevel::SetStartingTilesForCity(int32 startingTilesForCity) {
    this->m_StartingTilesForCity = startingTilesForCity;
}
inline int32 GameCore::Definition::CivilizationLevel::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CivilizationLevel::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::CivilizationLevel::GetStartingTilesForCity() const {
    return m_StartingTilesForCity;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanAnnexTilesWithReceivedInfluence() const {
    return m_CanAnnexTilesWithReceivedInfluence;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanAnnexTilesWithGold() const {
    return m_CanAnnexTilesWithGold;
}
inline uint32 GameCore::Definition::CivilizationLevel::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanEarnGreatPeople() const {
    return m_CanEarnGreatPeople;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanGiveInfluence() const {
    return m_CanGiveInfluence;
}
inline bool GameCore::Definition::CivilizationLevel::IsCanFoundCities() const {
    return m_CanFoundCities;
}
inline bool GameCore::Definition::CivilizationLevel::IsIgnoresUnitStrategicResourceRequirements() const {
    return m_IgnoresUnitStrategicResourceRequirements;
}
namespace GameCore::Definition {
inline void CivilizationLevel::SetCivilizationLevelType(const char * civilizationLevelType) {
    if (civilizationLevelType) {
        m_CivilizationLevelType = civilizationLevelType;
        m_CivilizationLevelTypeHash = GameCore::Utilities::MakeHash(civilizationLevelType);
    } else {
        m_CivilizationLevelType.Empty();
        m_CivilizationLevelTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void CivilizationLevel::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * CivilizationLevel::GetTypeName() const {
    return m_CivilizationLevelType.c_str();
}
}
namespace GameCore::Definition {
inline bool CivilizationLevel::IsCanAnnexTilesWithCulture() const { return m_CanAnnexTilesWithCulture; }
}
namespace GameCore::Definition {
inline bool CivilizationLevel::IsCanReceiveInfluence() const { return m_CanReceiveInfluence; }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const DiplomaticStartStateReferenceCollection & CivilizationLevel::GetDiplomaticStartCollection() const {
    return m_DiplomaticStartCollection;
}
}
namespace GameCore::Definition {
inline void CivilizationLevel::SetDiplomaticStartCollection(DiplomaticStartStateReferenceCollection && diplomaticStartCollection) {
    m_DiplomaticStartCollection = std::move(diplomaticStartCollection);
}
}
