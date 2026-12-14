#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class AgendaTag : public IProperties {
public:
    std::string m_AgendaTagType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTagTypeHash{};

    // Linux XP2 RVA 0x2282e00
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2220ff0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22a7940
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22a7e70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AgendaTagTypeHash; }
    // Linux XP2 RVA 0x2282e20
    void SetRandomAgendaCollection(AgendaReferenceCollection&& randomAgendaCollection) { m_RandomAgendaCollection = std::move(randomAgendaCollection); }

    DefinitionReferenceCollection<Agenda> m_RandomAgendaCollection{};

    // Linux XP2 RVA 0x29fbb00
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetRandomAgendaCollection() const { return m_RandomAgendaCollection; }

    void SetAgendaTagType(const char * agendaTagType);
    // XP2 declaration 0x2220fa0
    static void Construct();
    // XP2 declaration 0x22782f0
    // XP2 declaration 0x2278320
    void Destruct();
    // XP2 declaration 0x231a9e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
