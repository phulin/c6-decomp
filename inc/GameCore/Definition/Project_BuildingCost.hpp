#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Project; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Project_BuildingCost();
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
