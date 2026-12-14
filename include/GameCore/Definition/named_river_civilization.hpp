#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedRiverCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedRiver* m_NamedRiverReference{};

    // Linux XP2 RVA 0x2dea240
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2dea250
    [[nodiscard]] const NamedRiver* GetNamedRiverReference() const { return m_NamedRiverReference; }

};
}
