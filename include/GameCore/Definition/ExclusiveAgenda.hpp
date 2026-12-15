#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class ExclusiveAgenda : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetAgendaOneReference(const Agenda* agendaOneReference);
    void SetAgendaTwoReference(const Agenda* agendaTwoReference);

    void SetAgendaOne(const char * agendaOne);
    void SetAgendaTwo(const char * agendaTwo);
    ExclusiveAgenda();
    virtual ~ExclusiveAgenda();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Agenda* agenda_one_reference() const;
    [[nodiscard]] const Agenda* agenda_two_reference() const;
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
