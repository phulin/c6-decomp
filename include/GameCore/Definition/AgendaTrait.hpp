#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class AgendaTrait : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e8410
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x21e8430
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2221130
    AgendaTrait();
    // XP2 declaration 0x2221190
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278340
    // XP2 declaration 0x2278370
    virtual ~AgendaTrait();
    // XP2 declaration 0x22a8150
    void SetCollectionIndex(uint32_t index);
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
