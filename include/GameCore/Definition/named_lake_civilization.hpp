#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedLakeCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedLake* m_NamedLakeReference{};

    // Linux XP2 RVA 0x2df2cd0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2ce0
    [[nodiscard]] const NamedLake* GetNamedLakeReference() const { return m_NamedLakeReference; }

};
}
