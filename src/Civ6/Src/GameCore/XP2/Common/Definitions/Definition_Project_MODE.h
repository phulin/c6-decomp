#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_MODE; }

namespace GameCore::Definition {

class Project_MODECollectionBuilder {
public:
    // XP2 declaration 0x2206ca0
    static GameCore::Definition::Project_MODE * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206da0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206db0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Project_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Project_MODE::GetTypeHash() const {
    return m_ProjectTypeHash;
}
inline uint32 GameCore::Definition::Project_MODE::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

namespace GameCore::Definition {
inline void Project_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d600
inline const char * Project_MODE::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition
