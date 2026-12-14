#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_YieldConversion : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x285f780
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_PercentOfProductionRate{};

    // Linux XP2 RVA 0x285f790
    [[nodiscard]] std::int32_t GetPercentOfProductionRate() const { return m_PercentOfProductionRate; }

};
}
