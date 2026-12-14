#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Resource_Condition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2215980
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226c4b0
    Resource_Condition();
    // XP2 declaration 0x226c4f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226c500
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x227fd80
    // XP2 declaration 0x227fdb0
    virtual ~Resource_Condition();
    // XP2 declaration 0x22fd4c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22fd9f0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231ddd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231de00
    const char * GetTypeName() const;
    // XP2 declaration 0x2320480
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23204a0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ResourceTypeHash;  // 0x18
    String::Basic m_ResourceType;  // 0x20
    bool m_UnlocksFromEffect;  // 0x28
    const GameCore::Definition::Resource * m_ResourceReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
