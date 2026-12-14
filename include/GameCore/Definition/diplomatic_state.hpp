#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticState : public IProperties {
public:
    DefinitionReferenceCollection<DiplomaticStateAction> m_ValidActions{};

    // Linux XP2 RVA 0x208c4a0
    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticStateAction>& GetValidActions() const { return m_ValidActions; }

};
}
