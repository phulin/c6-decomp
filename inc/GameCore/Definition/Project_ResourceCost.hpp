#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Resource; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Project_ResourceCost final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_StartProductionCost;
    ::String::Basic m_ProjectType;
    ::String::Basic m_ResourceType;
    const GameCore::Definition::Project * m_ProjectReference;
    const GameCore::Definition::Resource * m_ResourceReference;
public:
    // XP2 declaration 0x2243590
    Project_ResourceCost() = default;
    // XP2 declaration 0x227edb0
    // XP2 declaration 0x227ede0
    virtual ~Project_ResourceCost();
    Project_ResourceCost(const GameCore::Definition::Project_ResourceCost &);
    Project_ResourceCost(GameCore::Definition::Project_ResourceCost &&);
    GameCore::Definition::Project_ResourceCost & operator=(const GameCore::Definition::Project_ResourceCost &);
    GameCore::Definition::Project_ResourceCost & operator=(GameCore::Definition::Project_ResourceCost &&);
    // XP2 declaration 0x229b990
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22435f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f2770
    void SetCollectionIndex(uint32 index);
    const char * GetProjectType() const;
    // XP2 declaration 0x2206dc0
    void SetProjectType(const char * projectType);
    const char * GetResourceType() const;
    // XP2 declaration 0x2206de0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x285f6b0
    int32 GetStartProductionCost() const;
    // XP2 declaration 0x2243600
    void SetStartProductionCost(int32 startProductionCost);
    // XP2 declaration 0x285f690
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229b9b0
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x285f6a0
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x229b9e0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231d610
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
