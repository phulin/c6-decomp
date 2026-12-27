#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Project_MODE final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ProjectTypeHash;
    uint32 m_PrereqImprovementHash;
    uint32 m_ResourceTypeHash;
    ::String::Basic m_ProjectType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqImprovement;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceType;
public:
    // XP2 declaration 0x2243500
    Project_MODE() = default;
    // XP2 declaration 0x227ed50
    // XP2 declaration 0x227ed90
    virtual ~Project_MODE();
    Project_MODE(const GameCore::Definition::Project_MODE &);
    Project_MODE(GameCore::Definition::Project_MODE &&);
    GameCore::Definition::Project_MODE & operator=(const GameCore::Definition::Project_MODE &);
    GameCore::Definition::Project_MODE & operator=(GameCore::Definition::Project_MODE &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2243580
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f1f60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f2490
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d600
    const char * GetTypeName() const;
    const char * GetPrereqImprovement() const;
    uint32 GetPrereqImprovementHash() const;
    // XP2 declaration 0x2206b60
    void SetPrereqImprovement(const char * prereqImprovement);
    const char * GetProjectType() const;
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x2206be0
    void SetProjectType(const char * projectType);
    const char * GetResourceType() const;
    // XP2 declaration 0x285fe30
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x2206c20
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231d5d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
