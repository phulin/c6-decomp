#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class MajorStartingUnit : public IProperties {
public:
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

public:
    // XP2 declaration 0x2201b90
    void SetDistrict(const char * district);
    // XP2 declaration 0x2201bd0
    void SetEra(const char * era);
    // XP2 declaration 0x2201bf0
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x2201c50
    void SetUnit(const char * unit);
    // XP2 declaration 0x223e210
    static void Construct();
    // XP2 declaration 0x223e2a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223e2b0
    void SetIsAiOnly(bool aiOnly);
    // XP2 declaration 0x223e2c0
    void SetDifficultyDelta(float difficultyDelta);
    // XP2 declaration 0x223e2d0
    void SetIsNotStartTile(bool notStartTile);
    // XP2 declaration 0x223e2e0
    void SetIsOnDistrictCreated(bool onDistrictCreated);
    // XP2 declaration 0x223e2f0
    void SetQuantity(int32_t quantity);
    // XP2 declaration 0x227dd30
    // XP2 declaration 0x227dd70
    void Destruct();
    // XP2 declaration 0x2291390
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299810
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    // XP2 declaration 0x2299840
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2299870
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x22e3dd0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cdc0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
