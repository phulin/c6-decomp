#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedOceanCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedOcean* m_NamedOceanReference{};

    // Linux XP2 RVA 0x2df2e10
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2e20
    [[nodiscard]] const NamedOcean* GetNamedOceanReference() const { return m_NamedOceanReference; }

};
}
