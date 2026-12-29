#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Project; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Project_BuildingCost final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ConsumedBuildingTypeHash;
    uint32 m_ProjectTypeHash;
    ::String::Basic m_ConsumedBuildingType;
    ::String::Basic m_ProjectType;
    const GameCore::Definition::Building * m_ConsumedBuildingReference;
    const GameCore::Definition::Project * m_ProjectReference;
public:
    // XP2 declaration 0x2242fe0
    Project_BuildingCost() = default;
    // XP2 declaration 0x227eca0
    // XP2 declaration 0x227ecd0
    Project_BuildingCost(const GameCore::Definition::Project_BuildingCost &);
    Project_BuildingCost(GameCore::Definition::Project_BuildingCost &&);
    GameCore::Definition::Project_BuildingCost & operator=(const GameCore::Definition::Project_BuildingCost &);
    GameCore::Definition::Project_BuildingCost & operator=(GameCore::Definition::Project_BuildingCost &&);
    // XP2 declaration 0x229b880
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2243040
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f1940
    void SetCollectionIndex(uint32 index);
    const char * GetConsumedBuildingType() const;
    uint32 GetConsumedBuildingTypeHash() const;
    // XP2 declaration 0x2206840
    void SetConsumedBuildingType(const char * consumedBuildingType);
    const char * GetProjectType() const;
    // XP2 declaration 0x285fd90
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x2206880
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x21d6200
    const GameCore::Definition::Building * GetConsumedBuildingReference() const;
    // XP2 declaration 0x229b8a0
    void SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference);
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229b8d0
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x231d590
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_BuildingCost; }

namespace GameCore::Definition {

class Project_BuildingCostCollectionBuilder {
public:
    // XP2 declaration 0x22068c0
    static GameCore::Definition::Project_BuildingCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206970
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x21d6200
inline const GameCore::Definition::Building * Project_BuildingCost::GetConsumedBuildingReference() const { return m_ConsumedBuildingReference; }

} // namespace GameCore::Definition

inline void GameCore::Definition::Project_BuildingCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Project_BuildingCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Project_BuildingCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Project_BuildingCost::GetProjectTypeHash() const {
    return m_ProjectTypeHash;
}

namespace GameCore::Definition {
inline void Project_BuildingCost::SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference) { m_ConsumedBuildingReference = consumedBuildingReference; }
}
namespace GameCore::Definition {
inline void Project_BuildingCost::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void Project_BuildingCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2206980
void ResolveReferences_Project_BuildingCostConsumedBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & project_BuildingCost, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x2206990
void ResolveReferences_Project_BuildingCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & project_BuildingCost, const GameCore::Definition::ProjectCollection & projectDefinitions);

} // namespace GameCore::Definition
