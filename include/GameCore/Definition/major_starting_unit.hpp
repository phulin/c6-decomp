#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class MajorStartingUnit : public IProperties {
public:
    std::string m_District{};
    std::string m_Era{};
    std::optional<std::string> m_MinDifficulty{};
    std::string m_Unit{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Era* m_EraReference{};

    // Linux XP2 RVA 0x2291390
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223e2a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e3dd0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x223e2b0
    void SetIsAiOnly(bool aiOnly) { m_AiOnly = aiOnly; }
    // Linux XP2 RVA 0x223e2c0
    void SetDifficultyDelta(float difficultyDelta) { m_DifficultyDelta = difficultyDelta; }
    // Linux XP2 RVA 0x223e2d0
    void SetIsNotStartTile(bool notStartTile) { m_NotStartTile = notStartTile; }
    // Linux XP2 RVA 0x223e2e0
    void SetIsOnDistrictCreated(bool onDistrictCreated) { m_OnDistrictCreated = onDistrictCreated; }
    // Linux XP2 RVA 0x223e2f0
    void SetQuantity(std::int32_t quantity) { m_Quantity = quantity; }
    // Linux XP2 RVA 0x2299810
    void SetDifficultyReference(const Difficulty* difficultyReference) { m_DifficultyReference = difficultyReference; }
    // Linux XP2 RVA 0x2299840
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }
    // Linux XP2 RVA 0x2299870
    void SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    float m_DifficultyDelta{};
    bool m_AiOnly{};
    bool m_OnDistrictCreated{};
    bool m_NotStartTile{};
    const Difficulty* m_DifficultyReference{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x2b2c350
    [[nodiscard]] float GetDifficultyDelta() const { return m_DifficultyDelta; }
    // Linux XP2 RVA 0x2b2c340
    [[nodiscard]] const Difficulty* GetDifficultyReference() const { return m_DifficultyReference; }
    // Linux XP2 RVA 0x2b2c320
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }
    // Linux XP2 RVA 0x2b2c310
    [[nodiscard]] bool IsAiOnly() const { return m_AiOnly; }
    // Linux XP2 RVA 0x2b2c380
    [[nodiscard]] bool IsNotStartTile() const { return m_NotStartTile; }
    // Linux XP2 RVA 0x2b2c360
    [[nodiscard]] bool IsOnDistrictCreated() const { return m_OnDistrictCreated; }

    std::uint32_t m_DistrictHash{};
    std::int32_t m_Quantity{};

    // Linux XP2 RVA 0x2b2c370
    [[nodiscard]] std::uint32_t GetDistrictHash() const { return m_DistrictHash; }
    // Linux XP2 RVA 0x2b2c330
    [[nodiscard]] std::int32_t GetQuantity() const { return m_Quantity; }

    void SetDistrict(const char * district);
    void SetEra(const char * era);
    void SetMinDifficulty(const char * minDifficulty);
    void SetUnit(const char * unit);
    // XP2 declaration 0x223e210
    static void Construct();
    // XP2 declaration 0x227dd30
    // XP2 declaration 0x227dd70
    void Destruct();
    // XP2 declaration 0x231cdc0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
