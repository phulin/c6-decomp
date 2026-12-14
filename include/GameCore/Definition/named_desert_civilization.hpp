#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedDesertCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedDesert* m_NamedDesertReference{};

    // Linux XP2 RVA 0x2df2a70
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2a80
    [[nodiscard]] const NamedDesert* GetNamedDesertReference() const { return m_NamedDesertReference; }

};
}
