#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomAgenda : public IProperties {
public:
    const Agenda* m_AgendaReference{};

    // Linux XP2 RVA 0x29fbc80
    [[nodiscard]] const Agenda* GetAgendaReference() const { return m_AgendaReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTypeHash{};
    std::int32_t m_GameLimit{};

    // Linux XP2 RVA 0x29fbbe0
    [[nodiscard]] std::uint32_t GetAgendaTypeHash() const { return m_AgendaTypeHash; }
    // Linux XP2 RVA 0x29fbce0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x29fbb60
    [[nodiscard]] std::int32_t GetGameLimit() const { return m_GameLimit; }

};
}
