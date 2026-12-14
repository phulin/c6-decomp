#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Feature_Remove : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d67b0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_Yield{};

    // Linux XP2 RVA 0x21d67c0
    [[nodiscard]] std::int32_t GetYield() const { return m_Yield; }

};
}
