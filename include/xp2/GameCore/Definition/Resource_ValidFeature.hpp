#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Resource_ValidFeature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2216620
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2216640
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226cf20
    Resource_ValidFeature();
    // XP2 declaration 0x226cf80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227ff30
    // XP2 declaration 0x227ff60
    virtual ~Resource_ValidFeature();
    // XP2 declaration 0x22ff3f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231df80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_FeatureType;  // 0x18
    String::Basic m_ResourceType;  // 0x20
};

} // namespace xp2::GameCore::Definition
