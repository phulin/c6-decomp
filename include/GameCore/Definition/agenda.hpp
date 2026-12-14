#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Agenda : public IProperties {
public:
    std::string m_AgendaType{};
    DefinitionReferenceCollection<Agenda> m_FirstExclusions{};
    DefinitionReferenceCollection<RandomAgenda> m_RandomAgendaCollection{};
    DefinitionReferenceCollection<Agenda> m_SecondExclusions{};

    // Linux XP2 RVA 0x1fce7f0
    [[nodiscard]] const char* GetAgendaType() const { return m_AgendaType.c_str(); }
    // Linux XP2 RVA 0x2b35380
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetFirstExclusions() const { return m_FirstExclusions; }
    // Linux XP2 RVA 0x29fbb30
    [[nodiscard]] const DefinitionReferenceCollection<RandomAgenda>& GetRandomAgendaCollection() const { return m_RandomAgendaCollection; }
    // Linux XP2 RVA 0x2b35390
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetSecondExclusions() const { return m_SecondExclusions; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTypeHash{};

    // Linux XP2 RVA 0x21040b0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2115210
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AgendaTypeHash; }

};
}
