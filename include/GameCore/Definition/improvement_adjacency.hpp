#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_Adjacency : public IProperties {
public:
    std::string m_YieldChangeId{};
    const Adjacency_YieldChange* m_YieldChangeReference{};

    // Linux XP2 RVA 0x2a41300
    [[nodiscard]] const char* GetYieldChangeId() const { return m_YieldChangeId.c_str(); }
    // Linux XP2 RVA 0x21d5df0
    [[nodiscard]] const Adjacency_YieldChange* GetYieldChangeReference() const { return m_YieldChangeReference; }

};
}
