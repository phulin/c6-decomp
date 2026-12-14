#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticStateAction : public IProperties {
public:
    bool m_TeamOnly{};
    const DiplomaticAction* m_DiplomaticActionReference{};

    // Linux XP2 RVA 0x208c4d0
    [[nodiscard]] const DiplomaticAction* GetDiplomaticActionReference() const { return m_DiplomaticActionReference; }
    // Linux XP2 RVA 0x2ab7040
    [[nodiscard]] bool IsTeamOnly() const { return m_TeamOnly; }

};
}
