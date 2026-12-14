#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Season : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2217630
    void SetDescription(const char * description);
    // XP2 declaration 0x2217650
    void SetSeasonType(const char * seasonType);
    // XP2 declaration 0x226e1e0
    Season();
    // XP2 declaration 0x226e240
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280320
    // XP2 declaration 0x2280350
    virtual ~Season();
    // XP2 declaration 0x2303c50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2304180
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231e310
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e340
    const char * GetTypeName() const;
    // XP2 declaration 0x29651f0
    const char * GetDescription() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_SeasonTypeHash;  // 0x18
    String::Basic m_Description;  // 0x20
    String::Basic m_SeasonType;  // 0x28
};

} // namespace xp2::GameCore::Definition
