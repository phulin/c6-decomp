#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class RandomAgendaCivicTag : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2244640
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f71b0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x2207eb0
    void SetAgendaTag(const char * agendaTag);
    // XP2 declaration 0x2207ed0
    void SetCivicType(const char * civicType);
    RandomAgendaCivicTag();
    virtual ~RandomAgendaCivicTag();
    // XP2 declaration 0x231d920
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_AgendaTag;  // 0x18
    std::string m_CivicType;  // 0x20
};

} // namespace GameCore::Definition
