#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class CivilizationLevel : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivilizationLevelTypeHash{};
    std::int32_t m_StartingTilesForCity{};
    std::string m_CivilizationLevelType{};
    bool m_CanAnnexTilesWithCulture{};
    bool m_CanAnnexTilesWithGold{};
    bool m_CanAnnexTilesWithReceivedInfluence{};
    bool m_CanBuildWonders{};
    bool m_CanEarnGreatPeople{};
    bool m_CanFoundCities{};
    bool m_CanGiveInfluence{};
    bool m_CanReceiveInfluence{};
    bool m_IgnoresUnitStrategicResourceRequirements{};
    DiplomaticStartStateReferenceCollection m_DiplomaticStartCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    void SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture);
    void SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold);
    void SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence);
    [[nodiscard]] bool IsCanBuildWonders() const;
    void SetIsCanBuildWonders(bool canBuildWonders);
    void SetIsCanEarnGreatPeople(bool canEarnGreatPeople);
    void SetIsCanFoundCities(bool canFoundCities);
    void SetIsCanGiveInfluence(bool canGiveInfluence);
    void SetIsCanReceiveInfluence(bool canReceiveInfluence);
    [[nodiscard]] std::uint32_t GetCivilizationLevelTypeHash() const;
    void SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements);
    void SetStartingTilesForCity(std::int32_t startingTilesForCity);
    [[nodiscard]] const DiplomaticStartStateReferenceCollection& GetDiplomaticStartCollection() const;
    void SetDiplomaticStartCollection(DiplomaticStartStateReferenceCollection&& diplomaticStartCollection);

    [[nodiscard]] bool IsCanAnnexTilesWithCulture() const;

    [[nodiscard]] bool IsCanAnnexTilesWithGold() const;
    [[nodiscard]] bool IsCanAnnexTilesWithReceivedInfluence() const;
    [[nodiscard]] bool IsCanEarnGreatPeople() const;
    [[nodiscard]] bool IsCanFoundCities() const;
    [[nodiscard]] bool IsCanGiveInfluence() const;
    [[nodiscard]] bool IsCanReceiveInfluence() const;
    [[nodiscard]] bool IsIgnoresUnitStrategicResourceRequirements() const;

    [[nodiscard]] std::int32_t GetStartingTilesForCity() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetCivilizationLevelType(const char * civilizationLevelType);
    CivilizationLevel();
    ~CivilizationLevel() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
