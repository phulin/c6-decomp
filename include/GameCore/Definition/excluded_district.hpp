#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ExcludedDistrict : public IProperties {
public:
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x2ae4820
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }

};
}
