#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Project_ResourceCost : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2206dc0
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2206de0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2243590
    Project_ResourceCost();
    // XP2 declaration 0x22435f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2243600
    void SetStartProductionCost(int32_t startProductionCost);
    // XP2 declaration 0x227edb0
    // XP2 declaration 0x227ede0
    virtual ~Project_ResourceCost();
    // XP2 declaration 0x229b990
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229b9b0
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x229b9e0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x22f2770
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d610
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_StartProductionCost;  // 0x18
    String::Basic m_ProjectType;  // 0x20
    String::Basic m_ResourceType;  // 0x28
    const GameCore::Definition::Project * m_ProjectReference;  // 0x30
    const GameCore::Definition::Resource * m_ResourceReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
