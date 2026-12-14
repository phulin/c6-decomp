#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class RandomAgendaEraTag : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2207fb0
    void SetAgendaTag(const char * agendaTag);
    // XP2 declaration 0x2207fd0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2244650
    RandomAgendaEraTag();
    // XP2 declaration 0x22446b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f1c0
    // XP2 declaration 0x227f1f0
    virtual ~RandomAgendaEraTag();
    // XP2 declaration 0x22f74b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d950
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_AgendaTag;  // 0x18
    std::string m_EraType;  // 0x20
};

} // namespace GameCore::Definition
