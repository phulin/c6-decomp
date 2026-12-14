#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedMountainCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedMountain* m_NamedMountainReference{};

    // Linux XP2 RVA 0x2df2ba0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2bb0
    [[nodiscard]] const NamedMountain* GetNamedMountainReference() const { return m_NamedMountainReference; }

};
}
