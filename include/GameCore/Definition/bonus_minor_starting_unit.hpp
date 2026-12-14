#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BonusMinorStartingUnit : public IProperties {
public:
    std::string m_District{};
    std::string m_Era{};
    std::optional<std::string> m_MinDifficulty{};
    std::string m_Unit{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Era* m_EraReference{};

    // Linux XP2 RVA 0x2284140
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22231e0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22af8a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22231f0
    void SetDifficultyDelta(float difficultyDelta) { m_DifficultyDelta = difficultyDelta; }
    // Linux XP2 RVA 0x2223200
    void SetIsOnDistrictCreated(bool onDistrictCreated) { m_OnDistrictCreated = onDistrictCreated; }
    // Linux XP2 RVA 0x2223210
    void SetQuantity(std::int32_t quantity) { m_Quantity = quantity; }
    // Linux XP2 RVA 0x2284160
    void SetDifficultyReference(const Difficulty* difficultyReference) { m_DifficultyReference = difficultyReference; }
    // Linux XP2 RVA 0x22841f0
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }
    // Linux XP2 RVA 0x2284220
    void SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    float m_DifficultyDelta{};
    bool m_OnDistrictCreated{};
    const Difficulty* m_DifficultyReference{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x2b2c420
    [[nodiscard]] float GetDifficultyDelta() const { return m_DifficultyDelta; }
    // Linux XP2 RVA 0x2b2c410
    [[nodiscard]] const Difficulty* GetDifficultyReference() const { return m_DifficultyReference; }
    // Linux XP2 RVA 0x2b2c3f0
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }
    // Linux XP2 RVA 0x2b2c430
    [[nodiscard]] bool IsOnDistrictCreated() const { return m_OnDistrictCreated; }

    std::uint32_t m_DistrictHash{};
    std::int32_t m_Quantity{};

    // Linux XP2 RVA 0x2b2c440
    [[nodiscard]] std::uint32_t GetDistrictHash() const { return m_DistrictHash; }
    // Linux XP2 RVA 0x2b2c400
    [[nodiscard]] std::int32_t GetQuantity() const { return m_Quantity; }

    void SetDistrict(const char * district);
    void SetEra(const char * era);
    void SetMinDifficulty(const char * minDifficulty);
    void SetUnit(const char * unit);
    // XP2 declaration 0x2223150
    static void Construct();
    // XP2 declaration 0x2278c70
    // XP2 declaration 0x2278cb0
    void Destruct();
    // XP2 declaration 0x231af10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
