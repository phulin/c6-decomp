#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ExcludedGreatPersonClass : public IProperties {
public:
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x29d3cf0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }

};
}
