#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_BonusYieldChange : public IProperties {
public:
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2a41520
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2a41500
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2a414f0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_BonusYieldChange{};

    // Linux XP2 RVA 0x2a41510
    [[nodiscard]] std::int32_t GetBonusYieldChange() const { return m_BonusYieldChange; }

};
}
