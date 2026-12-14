#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_Adjacency : public IProperties {
public:
    const Adjacency_YieldChange* m_YieldChangeReference{};

    // Linux XP2 RVA 0x21d5820
    [[nodiscard]] const Adjacency_YieldChange* GetYieldChangeReference() const { return m_YieldChangeReference; }

};
}
