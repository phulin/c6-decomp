#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class MutuallyExclusiveBuilding : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203500
    void SetBuilding(const char * building);
    // XP2 declaration 0x2203520
    void SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding);
    // XP2 declaration 0x223f4f0
    MutuallyExclusiveBuilding();
    // XP2 declaration 0x223f550
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e180
    // XP2 declaration 0x227e1b0
    virtual ~MutuallyExclusiveBuilding();
    // XP2 declaration 0x22854d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299e30
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2299e60
    void SetMutuallyExclusiveBuildingReference(const GameCore::Definition::Building * mutuallyExclusiveBuildingReference);
    // XP2 declaration 0x22e8830
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d0d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_Building;  // 0x18
    String::Basic m_MutuallyExclusiveBuilding;  // 0x20
    const GameCore::Definition::Building * m_BuildingReference;  // 0x28
    const GameCore::Definition::Building * m_MutuallyExclusiveBuildingReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
