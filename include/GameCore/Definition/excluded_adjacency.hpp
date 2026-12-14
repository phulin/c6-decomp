#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ExcludedAdjacency : public IProperties {
public:
    std::string m_YieldChangeId{};
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x2a414b0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x2a41490
    [[nodiscard]] const char* GetYieldChangeId() const { return m_YieldChangeId.c_str(); }

};
}
