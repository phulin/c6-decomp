#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class AiScoutUse : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x210f9c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21e8cf0
    void SetScoutUseType(const char * scoutUseType);
    // XP2 declaration 0x2221810
    AiScoutUse();
    // XP2 declaration 0x2221850
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278510
    // XP2 declaration 0x2278540
    virtual ~AiScoutUse();
    // XP2 declaration 0x22a9a90
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ab50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ab80
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ScoutUseTypeHash;  // 0x18
    String::Basic m_ScoutUseType;  // 0x20
};

} // namespace xp2::GameCore::Definition
