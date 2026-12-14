#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_InvalidAdjacentFeature : public IProperties {
public:
    const Feature* m_FeatureReference{};

    // Linux XP2 RVA 0x2a3e4a0
    [[nodiscard]] const Feature* GetFeatureReference() const { return m_FeatureReference; }

};
}
