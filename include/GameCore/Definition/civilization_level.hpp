#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CivilizationLevel : public IProperties {
public:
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

public:
    // XP2 declaration 0x1fe2310
    bool IsCanBuildWonders() const;
    // XP2 declaration 0x2096e30
    const GameCore::Definition::DiplomaticStartStateReferenceCollection & GetDiplomaticStartCollection() const;
    // XP2 declaration 0x2097220
    uint32_t GetCivilizationLevelTypeHash() const;
    // XP2 declaration 0x21eff10
    void SetCivilizationLevelType(const char * civilizationLevelType);
    // XP2 declaration 0x222a540
    static void Construct();
    // XP2 declaration 0x222a590
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222a5a0
    void SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture);
    // XP2 declaration 0x222a5b0
    void SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold);
    // XP2 declaration 0x222a5d0
    void SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence);
    // XP2 declaration 0x222a5f0
    void SetIsCanBuildWonders(bool canBuildWonders);
    // XP2 declaration 0x222a610
    void SetIsCanEarnGreatPeople(bool canEarnGreatPeople);
    // XP2 declaration 0x222a630
    void SetIsCanFoundCities(bool canFoundCities);
    // XP2 declaration 0x222a650
    void SetIsCanGiveInfluence(bool canGiveInfluence);
    // XP2 declaration 0x222a670
    void SetIsCanReceiveInfluence(bool canReceiveInfluence);
    // XP2 declaration 0x222a690
    void SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements);
    // XP2 declaration 0x222a6b0
    void SetStartingTilesForCity(int32_t startingTilesForCity);
    // XP2 declaration 0x227a070
    // XP2 declaration 0x227a0a0
    void Destruct();
    // XP2 declaration 0x228afe0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228b2c0
    void SetDiplomaticStartCollection(GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection);
    // XP2 declaration 0x22b8320
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b3d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b400
    const char * GetTypeName() const;
    // XP2 declaration 0x295ba50
    uint32_t GetCollectionIndex() const;
};
}
