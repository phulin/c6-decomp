#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {
class Season : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x226e240
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2303c50
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2304180
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_SeasonTypeHash; }

    // XP2 declaration 0x2217630
    void SetDescription(const char * description);
    // XP2 declaration 0x2217650
    void SetSeasonType(const char * seasonType);
    Season();
    virtual ~Season();
    // XP2 declaration 0x231e310
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e340
    const char * GetTypeName() const;
    // XP2 declaration 0x29651f0
    const char * GetDescription() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_SeasonTypeHash;  // 0x18
    std::string m_Description;  // 0x20
    std::string m_SeasonType;  // 0x28
};
}
