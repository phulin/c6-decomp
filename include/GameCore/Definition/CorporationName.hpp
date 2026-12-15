#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class CorporationName : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetID(std::int32_t iD);

    void SetNameType(const char * nameType);
    void SetTextKey(const char * textKey);
    CorporationName();
    virtual ~CorporationName();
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
