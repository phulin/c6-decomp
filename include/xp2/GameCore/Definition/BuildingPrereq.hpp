#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BuildingPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ed800
    void SetBuilding(const char * building);
    // XP2 declaration 0x21ed820
    void SetPrereqBuilding(const char * prereqBuilding);
    // XP2 declaration 0x22269d0
    BuildingPrereq();
    // XP2 declaration 0x2226a30
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2279400
    // XP2 declaration 0x2279430
    virtual ~BuildingPrereq();
    // XP2 declaration 0x22874a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22874c0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x22874f0
    void SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference);
    // XP2 declaration 0x22b4550
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b160
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_Building;  // 0x18
    String::Basic m_PrereqBuilding;  // 0x20
    const GameCore::Definition::Building * m_BuildingReference;  // 0x28
    const GameCore::Definition::Building * m_PrereqBuildingReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
