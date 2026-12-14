#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class AgendaTag : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e8320
    void SetAgendaTagType(const char * agendaTagType);
    // XP2 declaration 0x2220fa0
    AgendaTag();
    // XP2 declaration 0x2220ff0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22782f0
    // XP2 declaration 0x2278320
    virtual ~AgendaTag();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_AgendaTagTypeHash;  // 0x18
    String::Basic m_AgendaTagType;  // 0x20
    GameCore::Definition::AgendaReferenceCollection m_RandomAgendaCollection;  // 0x28
};

} // namespace xp2::GameCore::Definition
