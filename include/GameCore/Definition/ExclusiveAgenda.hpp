#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class ExclusiveAgenda : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f8620
    void SetAgendaOne(const char * agendaOne);
    // XP2 declaration 0x21f8640
    void SetAgendaTwo(const char * agendaTwo);
    // XP2 declaration 0x2233400
    ExclusiveAgenda();
    // XP2 declaration 0x2233460
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227bbf0
    // XP2 declaration 0x227bc20
    virtual ~ExclusiveAgenda();
    // XP2 declaration 0x2292930
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2292950
    void SetAgendaOneReference(const GameCore::Definition::Agenda * agendaOneReference);
    // XP2 declaration 0x2292980
    void SetAgendaTwoReference(const GameCore::Definition::Agenda * agendaTwoReference);
    // XP2 declaration 0x22ca5e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bec0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_AgendaOne;  // 0x18
    std::string m_AgendaTwo;  // 0x20
    const Agenda* m_AgendaOneReference;  // 0x28
    const Agenda* m_AgendaTwoReference;  // 0x30
};

} // namespace GameCore::Definition
