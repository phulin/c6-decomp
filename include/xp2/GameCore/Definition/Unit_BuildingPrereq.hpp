#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Unit_BuildingPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221e370
    void SetPrereqBuilding(const char * prereqBuilding);
    // XP2 declaration 0x221e390
    void SetUnit(const char * unit);
    // XP2 declaration 0x2276fb0
    Unit_BuildingPrereq();
    // XP2 declaration 0x2277010
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277020
    void SetNumSupported(int32_t numSupported);
    // XP2 declaration 0x2281a90
    // XP2 declaration 0x2281ac0
    virtual ~Unit_BuildingPrereq();
    // XP2 declaration 0x230fed0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ecf0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2325770
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2325790
    void SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference);
    // XP2 declaration 0x23257c0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_NumSupported;  // 0x18
    String::Basic m_PrereqBuilding;  // 0x20
    String::Basic m_Unit;  // 0x28
    const GameCore::Definition::Building * m_PrereqBuildingReference;  // 0x30
    const GameCore::Definition::Unit * m_UnitReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
