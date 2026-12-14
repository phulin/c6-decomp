#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedSeaCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedSea* m_NamedSeaReference{};

    // Linux XP2 RVA 0x2df2f50
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2f60
    [[nodiscard]] const NamedSea* GetNamedSeaReference() const { return m_NamedSeaReference; }

};
}
