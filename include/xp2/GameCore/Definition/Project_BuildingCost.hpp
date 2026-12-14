#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Project_BuildingCost : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2206840
    void SetConsumedBuildingType(const char * consumedBuildingType);
    // XP2 declaration 0x2206880
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2242fe0
    Project_BuildingCost();
    // XP2 declaration 0x2243040
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227eca0
    // XP2 declaration 0x227ecd0
    virtual ~Project_BuildingCost();
    // XP2 declaration 0x229b880
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229b8a0
    void SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference);
    // XP2 declaration 0x229b8d0
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x22f1940
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d590
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ConsumedBuildingTypeHash;  // 0x18
    uint32_t m_ProjectTypeHash;  // 0x1c
    String::Basic m_ConsumedBuildingType;  // 0x20
    String::Basic m_ProjectType;  // 0x28
    const GameCore::Definition::Building * m_ConsumedBuildingReference;  // 0x30
    const GameCore::Definition::Project * m_ProjectReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
