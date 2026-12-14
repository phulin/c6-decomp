#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class StartingGovernment : public IProperties {
public:
    bool m_Change{};
    const Government* m_GovernmentReference{};

    // Linux XP2 RVA 0x2b2c4a0
    [[nodiscard]] const Government* GetGovernmentReference() const { return m_GovernmentReference; }
    // Linux XP2 RVA 0x2b2c4b0
    [[nodiscard]] bool IsChange() const { return m_Change; }

};
}
