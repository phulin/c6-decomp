#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fe2310
bool GameCore::Definition::CivilizationLevel::IsCanBuildWonders() const {
    return m_CanBuildWonders;
}

// Linux XP2 RVA 0x1fe8360
uint32 GameCore::Definition::CivilizationLevel::GetTypeHash() const {
    return m_CivilizationLevelTypeHash;
}

// Linux XP2 RVA 0x2097220
uint32 GameCore::Definition::CivilizationLevel::GetCivilizationLevelTypeHash() const {
    return m_CivilizationLevelTypeHash;
}

// Linux XP2 RVA 0x222a590
void GameCore::Definition::CivilizationLevel::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222a5a0
void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture) {
    this->m_CanAnnexTilesWithCulture = canAnnexTilesWithCulture;
}

// Linux XP2 RVA 0x222a5b0
void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold) {
    this->m_CanAnnexTilesWithGold = canAnnexTilesWithGold;
}

// Linux XP2 RVA 0x222a5d0
void GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence) {
    this->m_CanAnnexTilesWithReceivedInfluence = canAnnexTilesWithReceivedInfluence;
}

// Linux XP2 RVA 0x222a5f0
void GameCore::Definition::CivilizationLevel::SetIsCanBuildWonders(bool canBuildWonders) {
    this->m_CanBuildWonders = canBuildWonders;
}

// Linux XP2 RVA 0x222a610
void GameCore::Definition::CivilizationLevel::SetIsCanEarnGreatPeople(bool canEarnGreatPeople) {
    this->m_CanEarnGreatPeople = canEarnGreatPeople;
}

// Linux XP2 RVA 0x222a630
void GameCore::Definition::CivilizationLevel::SetIsCanFoundCities(bool canFoundCities) {
    this->m_CanFoundCities = canFoundCities;
}

// Linux XP2 RVA 0x222a650
void GameCore::Definition::CivilizationLevel::SetIsCanGiveInfluence(bool canGiveInfluence) {
    this->m_CanGiveInfluence = canGiveInfluence;
}

// Linux XP2 RVA 0x222a670
void GameCore::Definition::CivilizationLevel::SetIsCanReceiveInfluence(bool canReceiveInfluence) {
    this->m_CanReceiveInfluence = canReceiveInfluence;
}

// Linux XP2 RVA 0x222a690
void GameCore::Definition::CivilizationLevel::SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements) {
    this->m_IgnoresUnitStrategicResourceRequirements = ignoresUnitStrategicResourceRequirements;
}

// Linux XP2 RVA 0x222a6b0
void GameCore::Definition::CivilizationLevel::SetStartingTilesForCity(int32 startingTilesForCity) {
    this->m_StartingTilesForCity = startingTilesForCity;
}

// Linux XP2 RVA 0x228afe0
int32 GameCore::Definition::CivilizationLevel::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b8320
void GameCore::Definition::CivilizationLevel::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2882d10
int32 GameCore::Definition::CivilizationLevel::GetStartingTilesForCity() const {
    return m_StartingTilesForCity;
}

// Linux XP2 RVA 0x2883140
bool GameCore::Definition::CivilizationLevel::IsCanAnnexTilesWithReceivedInfluence() const {
    return m_CanAnnexTilesWithReceivedInfluence;
}

// Linux XP2 RVA 0x28897f0
bool GameCore::Definition::CivilizationLevel::IsCanAnnexTilesWithGold() const {
    return m_CanAnnexTilesWithGold;
}

// Linux XP2 RVA 0x295ba50
uint32 GameCore::Definition::CivilizationLevel::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2b144e0
bool GameCore::Definition::CivilizationLevel::IsCanEarnGreatPeople() const {
    return m_CanEarnGreatPeople;
}

// Linux XP2 RVA 0x2b25850
bool GameCore::Definition::CivilizationLevel::IsCanGiveInfluence() const {
    return m_CanGiveInfluence;
}

// Linux XP2 RVA 0x2bab5f0
bool GameCore::Definition::CivilizationLevel::IsCanFoundCities() const {
    return m_CanFoundCities;
}

// Linux XP2 RVA 0x2bcd3b0
bool GameCore::Definition::CivilizationLevel::IsIgnoresUnitStrategicResourceRequirements() const {
    return m_IgnoresUnitStrategicResourceRequirements;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eff10
void CivilizationLevel::SetCivilizationLevelType(const char * civilizationLevelType) {
    if (civilizationLevelType) {
        m_CivilizationLevelType = civilizationLevelType;
        m_CivilizationLevelTypeHash = GameCore::Utilities::MakeHash(civilizationLevelType);
    } else {
        m_CivilizationLevelType.Empty();
        m_CivilizationLevelTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231b3d0
void CivilizationLevel::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b400
const char * CivilizationLevel::GetTypeName() const {
    return m_CivilizationLevelType.c_str();
}

// Linux XP2 RVA 0x2882d40
bool CivilizationLevel::IsCanAnnexTilesWithCulture() const { return m_CanAnnexTilesWithCulture; }

// Linux XP2 RVA 0x2b259a0
bool CivilizationLevel::IsCanReceiveInfluence() const { return m_CanReceiveInfluence; }

// Linux XP2 RVA 0x222a540
CivilizationLevel::CivilizationLevel() = default;

// Linux XP2 RVA 0x227a070
// Linux XP2 RVA 0x227a0a0
CivilizationLevel::~CivilizationLevel() = default;

// Linux XP2 RVA 0x2096e30
const DiplomaticStartStateReferenceCollection & CivilizationLevel::GetDiplomaticStartCollection() const {
    return m_DiplomaticStartCollection;
}

// Linux XP2 RVA 0x228b2c0
void CivilizationLevel::SetDiplomaticStartCollection(DiplomaticStartStateReferenceCollection && diplomaticStartCollection) {
    m_DiplomaticStartCollection = std::move(diplomaticStartCollection);
}

} // namespace GameCore::Definition
