#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Feature_AdjacentYield : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2bf6ac0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6ad0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

};
}
