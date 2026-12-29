#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_ResourceCost; }

namespace GameCore::Definition {

class Project_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x2206e00
    static GameCore::Definition::Project_ResourceCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206ec0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206ed0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x285f6a0
inline const GameCore::Definition::Resource * Project_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Project_ResourceCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_ResourceCost::SetStartProductionCost(int32 startProductionCost) {
    this->m_StartProductionCost = startProductionCost;
}
inline int32 GameCore::Definition::Project_ResourceCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Project_ResourceCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Project_ResourceCost::GetStartProductionCost() const {
    return m_StartProductionCost;
}

namespace GameCore::Definition {
inline void Project_ResourceCost::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void Project_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
inline void Project_ResourceCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Project * Project_ResourceCost::GetProjectReference() const { return m_ProjectReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2206ee0
void ResolveReferences_Project_ResourceCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & project_ResourceCost, const GameCore::Definition::ProjectCollection & projectDefinitions);
// XP2 declaration 0x2206ef0
void ResolveReferences_Project_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & project_ResourceCost, const GameCore::Definition::ResourceCollection & resourceDefinitions);

} // namespace GameCore::Definition
