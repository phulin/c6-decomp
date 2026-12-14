#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldDistrictCopy : public IProperties {
public:
    const Yield* m_NewYieldTypeReference{};
    const Yield* m_OldYieldTypeReference{};

    // Linux XP2 RVA 0x2869a80
    [[nodiscard]] const Yield* GetNewYieldTypeReference() const { return m_NewYieldTypeReference; }
    // Linux XP2 RVA 0x2869a70
    [[nodiscard]] const Yield* GetOldYieldTypeReference() const { return m_OldYieldTypeReference; }

};
}
