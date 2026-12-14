#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class CorporationName : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f1a30
    void SetNameType(const char * nameType);
    // XP2 declaration 0x21f1a50
    void SetTextKey(const char * textKey);
    // XP2 declaration 0x222b4a0
    CorporationName();
    // XP2 declaration 0x222b500
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222b510
    void SetID(int32_t iD);
    // XP2 declaration 0x227a420
    // XP2 declaration 0x227a450
    virtual ~CorporationName();
    // XP2 declaration 0x22bafa0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b5d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_ID;  // 0x18
    String::Basic m_NameType;  // 0x20
    String::Basic m_TextKey;  // 0x28
};

} // namespace xp2::GameCore::Definition
