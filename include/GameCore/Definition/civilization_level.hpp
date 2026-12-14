#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class CivilizationLevel : public IProperties {
public:
    std::string m_CivilizationLevelType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_CanBuildWonders{};
    DiplomaticStartStateReferenceCollection m_DiplomaticStartCollection{};

    // Linux XP2 RVA 0x228afe0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222a590
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x295ba50
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22b8320
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222a5a0
    void SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture) { m_CanAnnexTilesWithCulture = canAnnexTilesWithCulture; }
    // Linux XP2 RVA 0x222a5b0
    void SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold) { m_CanAnnexTilesWithGold = canAnnexTilesWithGold; }
    // Linux XP2 RVA 0x222a5d0
    void SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence) { m_CanAnnexTilesWithReceivedInfluence = canAnnexTilesWithReceivedInfluence; }
    // Linux XP2 RVA 0x1fe2310
    [[nodiscard]] bool IsCanBuildWonders() const { return m_CanBuildWonders; }
    // Linux XP2 RVA 0x222a5f0
    void SetIsCanBuildWonders(bool canBuildWonders) { m_CanBuildWonders = canBuildWonders; }
    // Linux XP2 RVA 0x222a610
    void SetIsCanEarnGreatPeople(bool canEarnGreatPeople) { m_CanEarnGreatPeople = canEarnGreatPeople; }
    // Linux XP2 RVA 0x222a630
    void SetIsCanFoundCities(bool canFoundCities) { m_CanFoundCities = canFoundCities; }
    // Linux XP2 RVA 0x222a650
    void SetIsCanGiveInfluence(bool canGiveInfluence) { m_CanGiveInfluence = canGiveInfluence; }
    // Linux XP2 RVA 0x222a670
    void SetIsCanReceiveInfluence(bool canReceiveInfluence) { m_CanReceiveInfluence = canReceiveInfluence; }
    // Linux XP2 RVA 0x2097220
    [[nodiscard]] std::uint32_t GetCivilizationLevelTypeHash() const { return m_CivilizationLevelTypeHash; }
    // Linux XP2 RVA 0x222a690
    void SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements) { m_IgnoresUnitStrategicResourceRequirements = ignoresUnitStrategicResourceRequirements; }
    // Linux XP2 RVA 0x222a6b0
    void SetStartingTilesForCity(std::int32_t startingTilesForCity) { m_StartingTilesForCity = startingTilesForCity; }
    // Linux XP2 RVA 0x2096e30
    [[nodiscard]] const DiplomaticStartStateReferenceCollection& GetDiplomaticStartCollection() const { return m_DiplomaticStartCollection; }
    // Linux XP2 RVA 0x228b2c0
    void SetDiplomaticStartCollection(DiplomaticStartStateReferenceCollection&& diplomaticStartCollection) { m_DiplomaticStartCollection = std::move(diplomaticStartCollection); }

    bool m_CanAnnexTilesWithCulture{};

    // Linux XP2 RVA 0x2882d40
    [[nodiscard]] bool IsCanAnnexTilesWithCulture() const { return m_CanAnnexTilesWithCulture; }

    bool m_CanAnnexTilesWithReceivedInfluence{};
    bool m_CanAnnexTilesWithGold{};
    bool m_CanEarnGreatPeople{};
    bool m_CanGiveInfluence{};
    bool m_CanReceiveInfluence{};
    bool m_CanFoundCities{};
    bool m_IgnoresUnitStrategicResourceRequirements{};

    // Linux XP2 RVA 0x28897f0
    [[nodiscard]] bool IsCanAnnexTilesWithGold() const { return m_CanAnnexTilesWithGold; }
    // Linux XP2 RVA 0x2883140
    [[nodiscard]] bool IsCanAnnexTilesWithReceivedInfluence() const { return m_CanAnnexTilesWithReceivedInfluence; }
    // Linux XP2 RVA 0x2b144e0
    [[nodiscard]] bool IsCanEarnGreatPeople() const { return m_CanEarnGreatPeople; }
    // Linux XP2 RVA 0x2bab5f0
    [[nodiscard]] bool IsCanFoundCities() const { return m_CanFoundCities; }
    // Linux XP2 RVA 0x2b25850
    [[nodiscard]] bool IsCanGiveInfluence() const { return m_CanGiveInfluence; }
    // Linux XP2 RVA 0x2b259a0
    [[nodiscard]] bool IsCanReceiveInfluence() const { return m_CanReceiveInfluence; }
    // Linux XP2 RVA 0x2bcd3b0
    [[nodiscard]] bool IsIgnoresUnitStrategicResourceRequirements() const { return m_IgnoresUnitStrategicResourceRequirements; }

    std::uint32_t m_CivilizationLevelTypeHash{};
    std::int32_t m_StartingTilesForCity{};

    // Linux XP2 RVA 0x2882d10
    [[nodiscard]] std::int32_t GetStartingTilesForCity() const { return m_StartingTilesForCity; }
    // Linux XP2 RVA 0x1fe8360
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivilizationLevelTypeHash; }

    void SetCivilizationLevelType(const char * civilizationLevelType);
    // XP2 declaration 0x222a540
    static void Construct();
    // XP2 declaration 0x227a070
    // XP2 declaration 0x227a0a0
    void Destruct();
    // XP2 declaration 0x231b3d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
