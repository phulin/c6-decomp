#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class CorporationName : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x222b500
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22bafa0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222b510
    void SetID(std::int32_t iD) { m_ID = iD; }

    // XP2 declaration 0x21f1a30
    void SetNameType(const char * nameType);
    // XP2 declaration 0x21f1a50
    void SetTextKey(const char * textKey);
    CorporationName();
    virtual ~CorporationName();
    // XP2 declaration 0x231b5d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_ID;  // 0x18
    std::string m_NameType;  // 0x20
    std::string m_TextKey;  // 0x28
};

} // namespace GameCore::Definition
