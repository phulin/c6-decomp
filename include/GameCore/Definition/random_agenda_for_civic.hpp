#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomAgendaForCivic : public IProperties {
public:
    DefinitionReferenceCollection<AgendaTag> m_AgendaTagCollection{};
    const Civic* m_CivicReference{};
    const Visibility* m_VisibilityReference{};

    // Linux XP2 RVA 0x2b02780
    [[nodiscard]] const DefinitionReferenceCollection<AgendaTag>& GetAgendaTagCollection() const { return m_AgendaTagCollection; }
    // Linux XP2 RVA 0x2b02760
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }
    // Linux XP2 RVA 0x2b02790
    [[nodiscard]] const Visibility* GetVisibilityReference() const { return m_VisibilityReference; }

    std::int32_t m_NumAgendas{};

    // Linux XP2 RVA 0x2b02770
    [[nodiscard]] std::int32_t GetNumAgendas() const { return m_NumAgendas; }

};
}
