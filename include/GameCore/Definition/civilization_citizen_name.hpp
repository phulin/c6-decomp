#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CivilizationCitizenName : public IProperties {
public:
    std::string m_CitizenName{};
    bool m_Female{};
    bool m_Modern{};

    // Linux XP2 RVA 0x29b3710
    [[nodiscard]] const char* GetCitizenName() const { return m_CitizenName.c_str(); }
    // Linux XP2 RVA 0x2b557c0
    [[nodiscard]] bool IsFemale() const { return m_Female; }
    // Linux XP2 RVA 0x2b557d0
    [[nodiscard]] bool IsModern() const { return m_Modern; }

};
}
