#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedVolcanoCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedVolcano* m_NamedVolcanoReference{};

    // Linux XP2 RVA 0x2dd9650
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2dd9660
    [[nodiscard]] const NamedVolcano* GetNamedVolcanoReference() const { return m_NamedVolcanoReference; }

};
}
