#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class AgendaTrait : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2221190
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22a8150
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x21e8410
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x21e8430
    void SetTraitType(const char * traitType);
    AgendaTrait();
    virtual ~AgendaTrait();
    // XP2 declaration 0x231aa40
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_AgendaType;  // 0x18
    std::string m_TraitType;  // 0x20
};

} // namespace GameCore::Definition
