#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Project_MODE : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2206b60
    void SetPrereqImprovement(const char * prereqImprovement);
    // XP2 declaration 0x2206be0
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2206c20
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2243500
    Project_MODE();
    // XP2 declaration 0x2243580
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227ed50
    // XP2 declaration 0x227ed90
    virtual ~Project_MODE();
    // XP2 declaration 0x22f1f60
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d5d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d600
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ProjectTypeHash;  // 0x18
    uint32_t m_PrereqImprovementHash;  // 0x1c
    uint32_t m_ResourceTypeHash;  // 0x20
    String::Basic m_ProjectType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqImprovement;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceType;  // 0x40
};

} // namespace xp2::GameCore::Definition
