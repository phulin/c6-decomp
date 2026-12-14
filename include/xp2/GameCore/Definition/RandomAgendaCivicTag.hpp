#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaCivicTag : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2207eb0
    void SetAgendaTag(const char * agendaTag);
    // XP2 declaration 0x2207ed0
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x22445e0
    RandomAgendaCivicTag();
    // XP2 declaration 0x2244640
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f170
    // XP2 declaration 0x227f1a0
    virtual ~RandomAgendaCivicTag();
    // XP2 declaration 0x22f71b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d920
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_AgendaTag;  // 0x18
    String::Basic m_CivicType;  // 0x20
};

} // namespace xp2::GameCore::Definition
