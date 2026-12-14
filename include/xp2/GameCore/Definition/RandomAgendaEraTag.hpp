#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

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
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_AgendaTag;  // 0x18
    String::Basic m_EraType;  // 0x20
};

} // namespace xp2::GameCore::Definition
