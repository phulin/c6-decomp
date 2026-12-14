#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class AgendaTag : public IProperties {
public:
    DefinitionReferenceCollection<Agenda> m_RandomAgendaCollection{};

    // Linux XP2 RVA 0x29fbb00
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetRandomAgendaCollection() const { return m_RandomAgendaCollection; }

public:
    // XP2 declaration 0x21e8320
    void SetAgendaTagType(const char * agendaTagType);
    // XP2 declaration 0x2220fa0
    static void Construct();
    // XP2 declaration 0x2220ff0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22782f0
    // XP2 declaration 0x2278320
    void Destruct();
    // XP2 declaration 0x2282e00
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2282e20
    void SetRandomAgendaCollection(GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x22a7940
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22a7e70
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231a9e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231aa10
    const char * GetTypeName() const;
};
}
