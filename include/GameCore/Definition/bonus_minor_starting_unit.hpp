#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BonusMinorStartingUnit : public IProperties {
public:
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

};
}
