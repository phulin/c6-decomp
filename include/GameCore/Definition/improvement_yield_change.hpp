#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_YieldChange : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d5db0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x21d5da0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

};
}
