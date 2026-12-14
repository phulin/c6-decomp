#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class AgendaTag : public IProperties {
public:
    DefinitionReferenceCollection<Agenda> m_RandomAgendaCollection{};

    // Linux XP2 RVA 0x29fbb00
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetRandomAgendaCollection() const { return m_RandomAgendaCollection; }

};
}
