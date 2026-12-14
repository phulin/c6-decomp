#pragma once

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

};
}
