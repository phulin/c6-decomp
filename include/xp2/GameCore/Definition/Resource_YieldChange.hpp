#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Resource_YieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2216720
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2216740
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x226cf90
    Resource_YieldChange();
    // XP2 declaration 0x226cff0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226d000
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227ff80
    // XP2 declaration 0x227ffb0
    virtual ~Resource_YieldChange();
    // XP2 declaration 0x22ff6f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dfb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2320190
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23205d0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_YieldChange;  // 0x18
    String::Basic m_ResourceType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    const GameCore::Definition::Yield * m_YieldReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
