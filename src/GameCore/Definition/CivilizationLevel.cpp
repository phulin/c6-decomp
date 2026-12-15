#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eff10
void CivilizationLevel::SetCivilizationLevelType(const char* civilizationLevelType) {
    m_CivilizationLevelType = civilizationLevelType ? civilizationLevelType : "";
    m_CivilizationLevelTypeHash = civilizationLevelType ? GameCore::Utilities::MakeHash(civilizationLevelType) : 0;
}

// Linux XP2 RVA 0x222a540
CivilizationLevel::CivilizationLevel() = default;

// Linux XP2 RVA 0x227a070
// Linux XP2 RVA 0x227a0a0
CivilizationLevel::~CivilizationLevel() = default;

// Linux XP2 RVA 0x231b3d0
void CivilizationLevel::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b400
const char* CivilizationLevel::GetTypeName() const {
    return m_CivilizationLevelType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228afe0
    [[nodiscard]] std::int32_t CivilizationLevel::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222a590
    void CivilizationLevel::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x295ba50
    [[nodiscard]] std::uint32_t CivilizationLevel::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22b8320
    void CivilizationLevel::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222a5a0
    void CivilizationLevel::SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture) { m_CanAnnexTilesWithCulture = canAnnexTilesWithCulture; }

    // Linux XP2 RVA 0x222a5b0
    void CivilizationLevel::SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold) { m_CanAnnexTilesWithGold = canAnnexTilesWithGold; }

    // Linux XP2 RVA 0x222a5d0
    void CivilizationLevel::SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence) { m_CanAnnexTilesWithReceivedInfluence = canAnnexTilesWithReceivedInfluence; }

    // Linux XP2 RVA 0x1fe2310
    [[nodiscard]] bool CivilizationLevel::IsCanBuildWonders() const { return m_CanBuildWonders; }

    // Linux XP2 RVA 0x222a5f0
    void CivilizationLevel::SetIsCanBuildWonders(bool canBuildWonders) { m_CanBuildWonders = canBuildWonders; }

    // Linux XP2 RVA 0x222a610
    void CivilizationLevel::SetIsCanEarnGreatPeople(bool canEarnGreatPeople) { m_CanEarnGreatPeople = canEarnGreatPeople; }

    // Linux XP2 RVA 0x222a630
    void CivilizationLevel::SetIsCanFoundCities(bool canFoundCities) { m_CanFoundCities = canFoundCities; }

    // Linux XP2 RVA 0x222a650
    void CivilizationLevel::SetIsCanGiveInfluence(bool canGiveInfluence) { m_CanGiveInfluence = canGiveInfluence; }

    // Linux XP2 RVA 0x222a670
    void CivilizationLevel::SetIsCanReceiveInfluence(bool canReceiveInfluence) { m_CanReceiveInfluence = canReceiveInfluence; }

    // Linux XP2 RVA 0x2097220
    [[nodiscard]] std::uint32_t CivilizationLevel::GetCivilizationLevelTypeHash() const { return m_CivilizationLevelTypeHash; }

    // Linux XP2 RVA 0x222a690
    void CivilizationLevel::SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements) { m_IgnoresUnitStrategicResourceRequirements = ignoresUnitStrategicResourceRequirements; }

    // Linux XP2 RVA 0x222a6b0
    void CivilizationLevel::SetStartingTilesForCity(std::int32_t startingTilesForCity) { m_StartingTilesForCity = startingTilesForCity; }

    // Linux XP2 RVA 0x2096e30
    [[nodiscard]] const DiplomaticStartStateReferenceCollection& CivilizationLevel::GetDiplomaticStartCollection() const { return m_DiplomaticStartCollection; }

    // Linux XP2 RVA 0x228b2c0
    void CivilizationLevel::SetDiplomaticStartCollection(DiplomaticStartStateReferenceCollection&& diplomaticStartCollection) { m_DiplomaticStartCollection = std::move(diplomaticStartCollection); }

    // Linux XP2 RVA 0x2882d40
    [[nodiscard]] bool CivilizationLevel::IsCanAnnexTilesWithCulture() const { return m_CanAnnexTilesWithCulture; }

    // Linux XP2 RVA 0x28897f0
    [[nodiscard]] bool CivilizationLevel::IsCanAnnexTilesWithGold() const { return m_CanAnnexTilesWithGold; }

    // Linux XP2 RVA 0x2883140
    [[nodiscard]] bool CivilizationLevel::IsCanAnnexTilesWithReceivedInfluence() const { return m_CanAnnexTilesWithReceivedInfluence; }

    // Linux XP2 RVA 0x2b144e0
    [[nodiscard]] bool CivilizationLevel::IsCanEarnGreatPeople() const { return m_CanEarnGreatPeople; }

    // Linux XP2 RVA 0x2bab5f0
    [[nodiscard]] bool CivilizationLevel::IsCanFoundCities() const { return m_CanFoundCities; }

    // Linux XP2 RVA 0x2b25850
    [[nodiscard]] bool CivilizationLevel::IsCanGiveInfluence() const { return m_CanGiveInfluence; }

    // Linux XP2 RVA 0x2b259a0
    [[nodiscard]] bool CivilizationLevel::IsCanReceiveInfluence() const { return m_CanReceiveInfluence; }

    // Linux XP2 RVA 0x2bcd3b0
    [[nodiscard]] bool CivilizationLevel::IsIgnoresUnitStrategicResourceRequirements() const { return m_IgnoresUnitStrategicResourceRequirements; }

    // Linux XP2 RVA 0x2882d10
    [[nodiscard]] std::int32_t CivilizationLevel::GetStartingTilesForCity() const { return m_StartingTilesForCity; }

    // Linux XP2 RVA 0x1fe8360
    [[nodiscard]] std::uint32_t CivilizationLevel::GetTypeHash() const { return m_CivilizationLevelTypeHash; }

}
