#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomAgendaInEra : public IProperties {
public:
    DefinitionReferenceCollection<AgendaTag> m_AgendaTagCollection{};
    const Era* m_EraReference{};
    const Visibility* m_VisibilityReference{};

    // Linux XP2 RVA 0x29fba30
    [[nodiscard]] const DefinitionReferenceCollection<AgendaTag>& GetAgendaTagCollection() const { return m_AgendaTagCollection; }
    // Linux XP2 RVA 0x29fba10
    [[nodiscard]] const Era* GetEraReference() const { return m_EraReference; }
    // Linux XP2 RVA 0x29fba40
    [[nodiscard]] const Visibility* GetVisibilityReference() const { return m_VisibilityReference; }

    std::int32_t m_NumAgendas{};

    // Linux XP2 RVA 0x29fba20
    [[nodiscard]] std::int32_t GetNumAgendas() const { return m_NumAgendas; }

};
}
